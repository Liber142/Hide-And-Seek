#include "hide_and_seek.h"

#include "skills/grenade.h"
#include "skills/laser.h"
#include "skills/server_skill.h"
#include "skills/shotgun.h"
#include "skills/skills.h"

#include <base/str.h>

#include <engine/shared/config.h>

#include <game/mapitems.h>
#include <game/server/entities/character.h>
#include <game/server/entities/pickup.h>
#include <game/server/gamecontext.h>
#include <game/server/player.h>

#include <insta/server/entities/ddnet_pvp/vanilla_projectile.h>

#include <algorithm>
#include <random>

std::mt19937
	CGameControllerHideAndSeek::M_S_RANDOM_ENGINE(std::random_device{}());

CGameControllerHideAndSeek::CGameControllerHideAndSeek(
	CGameContext *pGameServer) :
	CGameControllerDDRace(pGameServer)
{
	// if you do not need team red/blue or the red and blue flag from ctf
	// just do m_GameFlags = 0;
	m_GameFlags = 0;
	m_pGameType = "h&s";
	m_DefaultWeapon = WEAPON_GUN;

	m_HideAndSeekGameState = WAITING;

	m_pStatsTable = "hide_and_seek";
	m_pExtraColumns = nullptr; // new CHideAndSeekColumns();

	//	m_pSqlStats->SetExtraColumns(m_pExtraColumns);
	//	m_pSqlStats->CreateTable(m_pStatsTable);

	m_StartingTime = 10;

	m_apServerSkills[WEAPON_GRENADE] = std::make_unique<CServerSkill>(pGameServer, Config()->m_SvPickupsCooldown, WEAPON_GRENADE);
	m_apServerSkills[WEAPON_LASER] = std::make_unique<CServerSkill>(pGameServer, Config()->m_SvPickupsCooldown, WEAPON_LASER);
	m_apServerSkills[WEAPON_SHOTGUN] = std::make_unique<CServerSkill>(pGameServer, Config()->m_SvPickupsCooldown, WEAPON_SHOTGUN);
}

CGameControllerHideAndSeek::~CGameControllerHideAndSeek() = default;

void CGameControllerHideAndSeek::OnCharacterSpawn(class CCharacter *pChr)
{
	CGameControllerDDRace::OnCharacterSpawn(pChr);

	// give default weapons
	pChr->GiveWeapon(WEAPON_HAMMER, false, -1);
	pChr->GiveWeapon(WEAPON_GUN, false, -1);

	pChr->InitSkills();
	pChr->GiveSkill(WEAPON_GUN, new CGunSkill(pChr, Config()->m_SvAbilityCoolDown, WEAPON_GUN));
	pChr->GiveSkill(WEAPON_HAMMER, new CHammerSkill(pChr, -1, WEAPON_HAMMER));
	pChr->GiveSkill(WEAPON_GRENADE, new CGrenadeSkill(pChr, Config()->m_SvAbilityCoolDown, WEAPON_GRENADE, 1));
	pChr->GiveSkill(WEAPON_SHOTGUN, new CShotgunSkill(pChr, Config()->m_SvAbilityCoolDown, WEAPON_SHOTGUN, 1));
	pChr->GiveSkill(WEAPON_LASER, new CLaserSkill(pChr, Config()->m_SvAbilityCoolDown, WEAPON_LASER, 1));

	if(m_HideAndSeekGameState == RUNNING)
	{
		pChr->Pause(true);
		if(pChr->GetPlayer())
			pChr->GetPlayer()->Pause(CPlayer::PAUSE_SPEC, true);
	}
}

int CGameControllerHideAndSeek::OnCharacterDeath(CCharacter *pVictim, CPlayer *pKiller, int Weapon)
{
	pVictim->ClearSkills();
	pVictim->ClearDebuffs();

	return CGameControllerDDRace::OnCharacterDeath(pVictim, pKiller, Weapon);
}

void CGameControllerHideAndSeek::OnPlayerDisconnect(class CPlayer *pPlayer, const char *pReason)
{
	m_vSeekerIds.erase(std::remove(m_vSeekerIds.begin(), m_vSeekerIds.end(), pPlayer->GetCid()), m_vSeekerIds.end());
	CGameControllerDDRace::OnPlayerDisconnect(pPlayer, pReason);
}

void CGameControllerHideAndSeek::OnInit(bool ServerStart)
{
}

void CGameControllerHideAndSeek::Tick()
{
	for(CPlayer *pPlayer : GameServer()->m_apPlayers)
	{
		if(!pPlayer)
			continue;

		SetSkin(pPlayer);

		CCharacter *pChr = pPlayer->GetCharacter();
		if(!pChr)
			continue;

		pChr->TickDebuffs();

		for(int Weapon = 0; Weapon < NUM_WEAPONS; ++Weapon)
		{
			ISkill *pSkill = pChr->GetSkill(Weapon);
			if(pSkill != nullptr)
				pSkill->OnTick();
		}

		ISkill *pSkill = pChr->GetSkill(pChr->GetActiveWeapon());

		const float Progress = pSkill ? pSkill->CooldownProgress(Server()->Tick()) : 1.0f;

		pChr->SetArmor(static_cast<int>(Progress * 10.0f));
	}

	if(m_HideAndSeekGameState == WAITING)
	{
		int CountPlayer = 0;
		for(const CPlayer *pPlayer : GameServer()->m_apPlayers)
			if(pPlayer && pPlayer->IsPlaying())
				CountPlayer++;

		if(CountPlayer > 1)
		{
			m_StartStartingTick = Server()->Tick();
			m_HideAndSeekGameState = STARTING;
		}
	}
	if(m_HideAndSeekGameState == STARTING)
	{
		if(((Server()->Tick() - m_StartStartingTick) * Server()->TickSpeed()) >= m_StartingTime)
		{
			MakeRandomSeeker(Config()->m_SvNumSeekers);

			KillAllPlayers();
			m_StartCountingTick = Server()->Tick();

			m_HideAndSeekGameState = COUNTING;
		}
	}
	if(m_HideAndSeekGameState == COUNTING)
	{
		for(const int &SeekerId : m_vSeekerIds)
		{
			CPlayer *pSeaker = GameServer()->m_apPlayers[SeekerId];
			if(!pSeaker)
				continue;
			CCharacter *pChr = pSeaker->GetCharacter();
			if(!pChr)
				continue;
			if(!pChr->IsSeeker())
				pSeaker->GetCharacter()->SetRole(CCharacter::ERole::SEEKER);
			pSeaker->GetCharacter()->SetDeepFrozen(true);
		}

		HidePlayers();

		if((Server()->Tick() - m_StartCountingTick) / Server()->TickSpeed() >= Config()->m_SvCountingTime)
		{
			for(const int &SeekerId : m_vSeekerIds)
			{
				CPlayer *pSeaker = GameServer()->m_apPlayers[SeekerId];
				if(pSeaker && pSeaker->GetCharacter())
					pSeaker->GetCharacter()->SetDeepFrozen(false);
			}
			m_StartRoundTick = Server()->Tick();
			m_HideAndSeekGameState = RUNNING;
		}
	}
	if(m_HideAndSeekGameState == RUNNING)
	{
		HidePlayers();

		for(auto &pServerSkill : m_apServerSkills)
		{
			if(pServerSkill)
				pServerSkill->OnActivate();
		}

		if(DoEndRound())
		{
			EndRound();
			m_HideAndSeekGameState = ENDING;
		}
	}
	if(m_HideAndSeekGameState == ENDING)
	{
		m_StartStartingTick = Server()->Tick();
		m_HideAndSeekGameState = WAITING;
	}

	m_CurTime = Server()->Tick() / Server()->TickSpeed();

	if(IsTimeInterval(1))
		DisplayBroadcast();
}

void CGameControllerHideAndSeek::DisplayBroadcast()
{
	if(m_HideAndSeekGameState == WAITING)
		GameServer()->SendBroadcast("Waiting others                                                                                                        ", -1);
	int Seconds;
	switch(m_HideAndSeekGameState)
	{
	case STARTING:
		Seconds = m_StartingTime - (Server()->Tick() - m_StartStartingTick) / Server()->TickSpeed();
		break;
	case COUNTING:
		Seconds = Config()->m_SvCountingTime - (Server()->Tick() - m_StartCountingTick) / Server()->TickSpeed();
		break;
	case RUNNING:
		Seconds = Config()->m_SvRoundTime - (Server()->Tick() - m_StartRoundTick) / Server()->TickSpeed();
		break;
	default: return;
	}

	if(Seconds)
	{
		char Min[8], Sec[8], aTimer[128], aBuf[256];
		const int S = Seconds % 60;
		const int M = Seconds / 60;

		str_format(Sec, sizeof(Sec), (S < 10) ? "0%d" : "%d", S);
		str_format(Min, sizeof(Min), (M < 10) ? "0%d" : "%d", M);
		str_format(aTimer, sizeof(aTimer), "%s:%s                                                                                                        ", Min, Sec);
		switch(m_HideAndSeekGameState)
		{
		case STARTING: str_format(aBuf, sizeof(aBuf), "Starting %s", aTimer); break;
		case COUNTING: str_format(aBuf, sizeof(aBuf), "Hide!! %s", aTimer); break;
		case RUNNING: str_format(aBuf, sizeof(aBuf), "Lost %s", aTimer); break;
		default: return;
		}
		GameServer()->SendBroadcast(aBuf, -1);
	}
}

void CGameControllerHideAndSeek::StartRound()
{
}

void CGameControllerHideAndSeek::EndRound()
{
	for(CPlayer *pPlayer : GameServer()->m_apPlayers)
	{
		if(pPlayer == nullptr)
			continue;

		CCharacter *pChr = pPlayer->GetCharacter();
		if(pChr == nullptr)
			continue;

		if((Server()->Tick() - m_StartRoundTick) >= (Config()->m_SvRoundTime * Server()->TickSpeed()))
		{
			if(pPlayer->IsPlaying() && pChr->IsHider() && !pPlayer->IsPaused() && !pPlayer->m_IsDead)
				pPlayer->IncrementScore();
		}

		pChr->SetRole(CCharacter::ERole::HIDER);
		pChr->ClearDebuffs();
	}

	m_vSeekerIds.clear();
}

bool CGameControllerHideAndSeek::DoEndRound()
{
	int CountLive = 0;
	int CountSeekers = 0;
	for(const CPlayer *pPlayer : GameServer()->m_apPlayers)
	{
		if(!pPlayer)
			continue;

		const CCharacter *pCharacter = pPlayer->GetCharacter();
		if(!pPlayer->IsPaused() && pCharacter && pCharacter->IsHider() && pPlayer->GetTeam() != TEAM_SPECTATORS)
			CountLive++;
		if(!pPlayer->IsPaused() && pCharacter && pCharacter->IsSeeker() && pPlayer->GetTeam() != TEAM_SPECTATORS)
			CountSeekers++;
	}

	if(CountLive <= 0 || CountSeekers <= 0)
	{
		return true;
	}

	if((Server()->Tick() - m_StartRoundTick) >= (Config()->m_SvRoundTime * Server()->TickSpeed()))
	{
		return true;
	}

	return false;
}

void CGameControllerHideAndSeek::HidePlayers()
{
	for(CPlayer *pPlayer : GameServer()->m_apPlayers)
	{
		if(pPlayer == nullptr)
			continue;

		CCharacter *pChr = pPlayer->GetCharacter();
		if(pChr == nullptr)
			continue;

		auto DoHide = [pChr](bool Hide) {
			pChr->SetCollisionDisabled(Hide);
			pChr->m_Hidden = Hide;
		};

		if(pChr->m_HideTime > 0)
		{
			DoHide(true);
			pChr->m_HideTime--;
		}
		else
			DoHide(false);

		if(IsHookedByOther(pPlayer))
			DoHide(false);
	}
}

bool CGameControllerHideAndSeek::IsHookedByOther(CPlayer *pPlayer)
{
	for(CPlayer *pOtherPlayer : GameServer()->m_apPlayers)
	{
		if(!pOtherPlayer || pOtherPlayer->GetCid() == pPlayer->GetCid())
			continue;

		if(pOtherPlayer->GetCharacter() && pOtherPlayer->GetCharacter()->IsSeeker())
		{
			CPlayer *pHookedPlayer = GetPlayerOrNullptr(
				pOtherPlayer->GetCharacter()->HookedPlayer());
			if(!pHookedPlayer)
				continue;
			if(pHookedPlayer->GetCid() == pPlayer->GetCid())
			{
				return true;
			}
		}
	}

	return false;
}

void CGameControllerHideAndSeek::KillAllPlayers()
{
	for(CPlayer *pPlayer : GameServer()->m_apPlayers)
	{
		if(!pPlayer)
			continue;

		if(pPlayer->IsPaused())
			pPlayer->Pause(CPlayer::PAUSE_NONE, true);

		pPlayer->KillCharacter();
	}
}

void CGameControllerHideAndSeek::SetSkin(CPlayer *pPlayer)
{
	if(pPlayer == nullptr)
		return;

	const CCharacter *pChr = pPlayer->GetCharacter();
	if(pChr == nullptr)
		return;

	if(pChr->m_Hidden)
	{
		pPlayer->m_SkinInfoManager.SetSkinName(
			ESkinPrio::HIGH, Config()->m_SvHiddenSkin);
		return;
	}

	if(pPlayer->GetCharacter() && pPlayer->GetCharacter()->IsSeeker())
	{
		pPlayer->m_SkinInfoManager.SetSkinName(
			ESkinPrio::HIGH, Config()->m_SvSeekerSkin);
		return;
	}

	char aBuf[16];
	pPlayer->m_SkinInfoManager.SkinName(aBuf, sizeof(aBuf));
	if(str_comp(aBuf, Config()->m_SvSeekerSkin) == 0 || str_comp(aBuf, Config()->m_SvHiddenSkin) == 0)
	{
		pPlayer->m_SkinInfoManager.SetSkinName(ESkinPrio::HIGH, "default");
		return;
	}

	pPlayer->m_SkinInfoManager.UnsetAll(ESkinPrio::HIGH);
}

bool CGameControllerHideAndSeek::OnFireWeapon(
	CCharacter &Character, int &Weapon, vec2 &Direction, vec2 &MouseTarget, vec2 &ProjStartPos)
{
	ISkill *pSkill = Character.GetSkill(Weapon);

	if(pSkill && pSkill->OnFireWeapon(Direction, MouseTarget, ProjStartPos))
		return true;

	return CGameControllerDDRace::OnFireWeapon(
		Character, Weapon, Direction, MouseTarget, ProjStartPos);
}

bool CGameControllerHideAndSeek::SkipDamage(
	int Dmg, int From, int Weapon, const CCharacter *pCharacter, bool &ApplyForce)
{
	const CPlayer *pPlayer = GetPlayerOrNullptr(From);
	if(m_HideAndSeekGameState == RUNNING || m_HideAndSeekGameState == COUNTING)
	{
		if(pPlayer && pPlayer->GetCharacter() && pPlayer->GetCharacter()->IsHider() && pCharacter->IsHider() && Weapon == WEAPON_HAMMER)
		{
			ApplyForce = true;
		}
	}
	return true;
}

bool CGameControllerHideAndSeek::OnCharacterTakeDamage(
	vec2 &Force, int &Dmg, int &From, int &Weapon, CCharacter &Character)
{
	bool ApplyForce = false;

	if(SkipDamage(Dmg, From, Weapon, &Character, ApplyForce))
		Dmg = 0;

	CPlayer *pPlayerFrom = GetPlayerOrNullptr(From);
	if(pPlayerFrom == nullptr)
		return ApplyForce;

	CCharacter *pChr = pPlayerFrom->GetCharacter();
	if(pChr == nullptr)
		return ApplyForce;
	ISkill *pSkill = pChr->GetSkill(Weapon);

	if(pSkill)
		return pSkill->OnCharacterTakeDamage(Force, Dmg, Character);

	return ApplyForce;
}

bool CGameControllerHideAndSeek::OnLaserHit(int Bounces, int From, int Weapon, CCharacter *pVictim)
{
	const auto Return = [&]() {
		return CGameControllerDDRace::OnLaserHit(Bounces, From, Weapon, pVictim);
	};

	CPlayer *pPlayerFrom = GetPlayerOrNullptr(From);
	if(pPlayerFrom == nullptr)
		return Return();

	CCharacter *pChr = pPlayerFrom->GetCharacter();
	if(pChr == nullptr)
		return Return();

	ISkill *pSkill = pChr->GetSkill(Weapon);

	if(pSkill)
		return pSkill->OnLaserHit(Bounces, From, pVictim);

	return Return();
}

void CGameControllerHideAndSeek::HandleCharacterTiles(
	CCharacter *pChr, int MapIndex)
{
	if(pChr && pChr->GetPlayer() && GameServer()->Collision()->GetSwitchType(MapIndex) == TILE_FREEZE)
	{
		if(pChr->IsHider())
		{
			if(pChr->m_HideTime < 5)
				pChr->m_HideTime = 2;
		}
	}
}

bool CGameControllerHideAndSeek::ForceNetworkClipping(
	const CEntity *pEntity, int SnappingClient, vec2 CheckPos)
{
	auto CallParent = [this, pEntity, SnappingClient, CheckPos]() {
		return CGameControllerDDRace::ForceNetworkClipping(
			pEntity, SnappingClient, CheckPos);
	};

	const CCharacter *pChr = dynamic_cast<const CCharacter *>(pEntity);
	if(!pChr || !pChr->GetPlayer())
		return CallParent();

	if(pChr->GetPlayer()->GetCid() != SnappingClient)
	{
		const CPlayer *pPlayer = GameServer()->m_apPlayers[SnappingClient];
		if(!pPlayer)
			return CallParent();

		if(m_HideAndSeekGameState == COUNTING && pPlayer->GetCharacter() && pPlayer->GetCharacter()->IsSeeker() && pChr->IsHider())
		{
			return true;
		}
		if(pPlayer->GetCharacter() && pPlayer->GetCharacter()->IsSeeker())
		{
			return pChr->m_Hidden;
		}
	}

	return CallParent();
}

void CGameControllerHideAndSeek::ModifyCharacterTuning(CCharacter *pChr, CTuningParams &Tuning)
{
	pChr->ModifyTuning(Tuning);
}

void CGameControllerHideAndSeek::SnapDDNetCharacter(int SnappingClient, CCharacter *pChr, CNetObj_DDNetCharacter *pDDNetCharacter)
{
	CGameControllerDDRace::SnapDDNetCharacter(SnappingClient, pChr, pDDNetCharacter);

	pChr->ModifySnap(SnappingClient, *pDDNetCharacter);
}

int CGameControllerHideAndSeek::SnapGameInfoExFlags2(int SnappingClient, int DDRaceFlags)
{
	return GAMEINFOFLAG2_HUD_AMMO | GAMEINFOFLAG2_HUD_HEALTH_ARMOR;
}

int CGameControllerHideAndSeek::SnapGameInfoExFlags(int SnappingClient, int DDRaceFlags)
{
	CPlayer *pPlayer = GetPlayerOrNullptr(SnappingClient);
	int Flags =
		GAMEINFOFLAG_PREDICT_VANILLA | // ddnet-insta
		GAMEINFOFLAG_ENTITIES_VANILLA | // ddnet-insta
		GAMEINFOFLAG_BUG_VANILLA_BOUNCE | // ddnet-insta
		GAMEINFOFLAG_GAMETYPE_VANILLA | // ddnet-insta
		/* GAMEINFOFLAG_TIMESCORE | */ // ddnet-insta
		/* GAMEINFOFLAG_GAMETYPE_RACE | */ // ddnet-insta
		/* GAMEINFOFLAG_GAMETYPE_DDRACE | */ // ddnet-insta
		/* GAMEINFOFLAG_GAMETYPE_DDNET | */ // ddnet-insta
		/* GAMEINFOFLAG_UNLIMITED_AMMO | */
		GAMEINFOFLAG_RACE_RECORD_MESSAGE |
		GAMEINFOFLAG_ALLOW_EYE_WHEEL |
		GAMEINFOFLAG_ALLOW_HOOK_COLL | // https://github.com/ddnet-insta/ddnet-insta/issues/195
		GAMEINFOFLAG_ALLOW_ZOOM |
		GAMEINFOFLAG_BUG_DDRACE_GHOST |
		/* GAMEINFOFLAG_BUG_DDRACE_INPUT | */ // https://github.com/ddnet-insta/ddnet-insta/issues/161
		GAMEINFOFLAG_PREDICT_DDRACE |
		GAMEINFOFLAG_PREDICT_DDRACE_TILES |
		GAMEINFOFLAG_ENTITIES_DDNET |
		GAMEINFOFLAG_ENTITIES_DDRACE |
		GAMEINFOFLAG_ENTITIES_RACE |
		GAMEINFOFLAG_RACE;

	// Unsetting this alone is not enough see also `SnapPlayerTime()`
	if(pPlayer && PlayerScoreKind(pPlayer) == EScoreKind::TIME)
		Flags |= GAMEINFOFLAG_TIMESCORE;

	if(!g_Config.m_SvAllowZoom) //ddnet-insta
		Flags &= ~(GAMEINFOFLAG_ALLOW_ZOOM);

	return Flags;
}

void CGameControllerHideAndSeek::SeekerAbility(CPlayer *pPlayer)
{
}

void CGameControllerHideAndSeek::OnPauseChatCmd(IConsole::IResult *pResult, void *pUserData)
{
}

void CGameControllerHideAndSeek::OnSpecChatCmd(IConsole::IResult *pResult, void *pUserData)
{
}

void CGameControllerHideAndSeek::OnKillChatCmd(IConsole::IResult *pResult, void *pUserData)
{
}

bool CGameControllerHideAndSeek::OnKillNetMessage(int ClientId)
{
	return true;
}

void CGameControllerHideAndSeek::MakeRandomSeeker(int Count)
{
	int aPlayingIds[MAX_CLIENTS] = {-1};
	int Players = 0;

	for(const auto &pPlayer : GameServer()->m_apPlayers)
	{
		if(!pPlayer)
			continue;

		bool Found = false;
		for(const int &pLastSeekerId : m_vLastSeekersIds)
		{
			if(pLastSeekerId == pPlayer->GetCid())
				Found = true;
		}
		if(Found)
		{
			continue;
		}

		if(!pPlayer->m_IsDead)
			aPlayingIds[Players++] = pPlayer->GetCid();
	}

	if(!m_vLastSeekersIds.empty() && aPlayingIds[0] < 0)
	{
		m_vLastSeekersIds.clear();
		MakeRandomSeeker(Count);
		return;
	}

	std::shuffle(aPlayingIds, aPlayingIds + Players, M_S_RANDOM_ENGINE);
	if(Count > Players)
	{
		if(!m_vLastSeekersIds.empty())
		{
			m_vLastSeekersIds.clear();
			MakeRandomSeeker(Count);
			return;
		}
		Count = Players - 1;
	}

	for(int i = 0; i < Count; i++)
	{
		m_vSeekerIds.push_back(aPlayingIds[i]);
		m_vLastSeekersIds.push_back(aPlayingIds[i]);
	}
}

REGISTER_GAMEMODE(hide_and_seek, CGameControllerHideAndSeek(pGameServer));
