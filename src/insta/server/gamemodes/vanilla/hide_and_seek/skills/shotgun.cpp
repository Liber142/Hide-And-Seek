#include "shotgun.h"

#include <base/math.h>
#include <base/vmath.h>

#include <engine/server.h>

#include <game/server/entities/character.h>
#include <game/server/gamecontext.h>
#include <game/server/gamecontroller.h>
#include <game/server/player.h>

#include <insta/server/entities/ddnet_pvp/vanilla_projectile.h>
#include <insta/server/gamemodes/vanilla/hide_and_seek/hide_and_seek.h>

CShotgunSkill::CShotgunSkill(const CPlayer &Player, int CooldownSeconds, int Weapon, int Ammo) :
	CBaseSkill::CBaseSkill(Player, CooldownSeconds, Weapon, Ammo)
{
}

CBaseSkill::EActivation CShotgunSkill::Activate(CCharacter &Character, vec2 &Direction, vec2 &MouseTarget, vec2 &ProjStartPos)
{
	return EActivation::KEEP_SHOT;
}

bool CShotgunSkill::OnCharacterTakeDamage(vec2 &Force, int &Dmg, int &From, CCharacter &Character)
{
	CPlayer *pVictim = Character.GetPlayer();
	CPlayer *pDamager = Character.GameServer()->m_apPlayers[From];

	if(!pVictim || !pDamager)
		return false;
	if(pVictim == pDamager)
		return false;
	if(pVictim->m_Seeker == pDamager->m_Seeker)
		return false;

	vec2 Velocity = Character.GetCore().m_Vel;
	Character.SetVelocity(Velocity);

	const int VictimId = pVictim->GetCid();
	const bool WasSlowed = IsSlowed(Character);
	m_pGameServer = Character.GameServer();
	m_aSlowUntilTick[VictimId] = Character.Server()->Tick() + Character.Server()->TickSpeed() * SLOW_DURATION_SECONDS;

	if(!WasSlowed)
		SendSlowTuning(VictimId);
	return true;
}

bool CShotgunSkill::IsSlowed(CCharacter &Character) const
{
	return m_aSlowUntilTick[Character.GetPlayer()->GetCid()] > Character.Server()->Tick();
}

void CShotgunSkill::SendSlowTuning(int ClientId)
{
	CTuningParams Params = *m_pGameServer->GlobalTuning();
	Params.m_GroundControlSpeed = Params.m_GroundControlSpeed * SLOW_FACTOR;
	Params.m_GroundControlAccel = Params.m_GroundControlAccel * SLOW_FACTOR;
	Params.m_AirControlSpeed = Params.m_AirControlSpeed * SLOW_FACTOR;
	Params.m_AirControlAccel = Params.m_AirControlAccel * SLOW_FACTOR;
	Params.m_VelrampStart = 250.0f;
	Params.m_VelrampRange = 500.0f;
	Params.m_VelrampCurvature = 2.0f;
	m_pGameServer->TuningList()[SLOW_TUNE_ZONE] = Params;
	m_pGameServer->SendTuningParams(ClientId, SLOW_TUNE_ZONE);
}

void CShotgunSkill::OnAnyCharacterSpawn(CCharacter &Character)
{
	m_aSlowUntilTick[Character.GetPlayer()->GetCid()] = 0;
}

void CShotgunSkill::OnAnyCharacterTick(CCharacter &Character)
{
	CPlayer *pPlayer = Character.GetPlayer();
	const int ClientId = pPlayer->GetCid();

	if(m_aSlowUntilTick[ClientId] == Character.Server()->Tick())
		Character.GameServer()->SendTuningParams(ClientId, Character.m_TuneZone);

	else if(IsSlowed(Character) && pPlayer->m_TuneZone != pPlayer->m_TuneZoneOld)
		SendSlowTuning(ClientId);
}

int CShotgunSkill::OverrideTuneZone(CCharacter &Character, int MapZone)
{
	return IsSlowed(Character) ? SLOW_TUNE_ZONE : MapZone;
}

void CShotgunSkill::SnapDDNetCharacter(CCharacter &Character, CNetObj_DDNetCharacter &Obj)
{
	if(IsSlowed(Character))
		Obj.m_TuneZoneOverride = SLOW_TUNE_ZONE;
}

void CShotgunSkill::OnRemove()
{
	if(!m_pGameServer)
		return;

	const int Now = m_pGameServer->Server()->Tick();
	for(int i = 0; i < MAX_CLIENTS; i++)
	{
		if(m_aSlowUntilTick[i] > Now && m_pGameServer->m_apPlayers[i])
			m_pGameServer->SendTuningParams(i, m_pGameServer->m_apPlayers[i]->m_TuneZone);
		m_aSlowUntilTick[i] = 0;
	}
}
