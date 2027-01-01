#include "skills.h"

#include <base/math.h>
#include <base/vmath.h>

#include <engine/server.h>
#include <engine/shared/config.h>

#include <game/server/entities/character.h>
#include <game/server/gamecontext.h>
#include <game/server/gamecontroller.h>
#include <game/server/player.h>

#include <insta/server/entities/ddnet_pvp/vanilla_projectile.h>
#include <insta/server/gamemodes/vanilla/hide_and_seek/hide_and_seek.h>

CHammerSkill::CHammerSkill(CCharacter *pCharacter, int CooldownSeconds, int Weapon, int Ammo) :
	CBaseSkill(pCharacter, CooldownSeconds, Weapon, Ammo)
{
}

CBaseSkill::EActivation CHammerSkill::Activate(vec2 &Direction, vec2 &MouseTarget, vec2 &ProjStartPos)
{
	return EActivation::IGNORED;
}

void CHammerSkill::Update()
{
}

bool CHammerSkill::OnCharacterTakeDamage(vec2 &Force, int &Dmg, CCharacter &Character)
{
	if(m_pCharacter->IsSeeker() && Character.IsHider())
	{
		if(!Character.IsPaused())
		{
			Character.Pause(true);
			Character.GetPlayer()->Pause(CPlayer::PAUSE_SPEC, true);
		}

		CPlayer *pPlayer = m_pCharacter->GetPlayer();
		if(pPlayer == nullptr)
			return false;

		if(!Character.IsPaused())
		{
			pPlayer->IncrementScore();
			GameServer()->m_pController->SendDeathInfoMessage(&Character, pPlayer->GetCid(), m_Weapon, 0);
			GameServer()->m_pController->SendDeathEvent(&Character, pPlayer->GetCid(), m_Weapon);
		}
	}
	return false;
}

CGunSkill::CGunSkill(CCharacter *pCharacter, int CooldownSeconds, int Weapon, int Ammo) :
	CBaseSkill(pCharacter, CooldownSeconds, Weapon, Ammo)
{
}

CBaseSkill::EActivation CGunSkill::Activate(vec2 &Direction, vec2 &MouseTarget, vec2 &ProjStartPos)
{
	if(m_pCharacter->IsSeeker())
		return SeekerActivate(Direction, MouseTarget, ProjStartPos);
	else
		return HiderActivate(Direction, MouseTarget, ProjStartPos);
}

CBaseSkill::EActivation CGunSkill::HiderActivate(vec2 &Direction, vec2 &MouseTarget, vec2 &ProjStartPos)
{
	CPlayer *pPlayer = m_pCharacter->GetPlayer();
	if(!pPlayer)
		return EActivation::IGNORED;

	m_pCharacter->m_HideTime = DURATION_SECONDS * m_pCharacter->Server()->TickSpeed();
	GameServer()->CreateSound(m_pCharacter->GetPos(), SOUND_PLAYER_PAIN_LONG);
	return EActivation::KEEP_SHOT;
}

CBaseSkill::EActivation CGunSkill::SeekerActivate(vec2 &Direction, vec2 &MouseTarget, vec2 &ProjStartPos)
{
	const vec2 Pos = m_pCharacter->GetPos();
	CCharacter *pClosest = nullptr;

	for(CPlayer *pPlayer : GameServer()->m_apPlayers)
	{
		if(!pPlayer || !pPlayer->GetCharacter() || pPlayer->GetCharacter()->IsSeeker() || !pPlayer->IsPlaying() || pPlayer->IsPaused())
			continue;

		CCharacter *pTarget = pPlayer->GetCharacter();
		if(pTarget && (!pClosest || distance(pTarget->GetPos(), Pos) < distance(pClosest->GetPos(), Pos)))
			pClosest = pTarget;
	}

	if(!pClosest)
		return EActivation::IGNORED;

	GameServer()->CreatePlayerSpawn(pClosest->GetPos());
	GameServer()->CreateSound(pClosest->GetPos(), SOUND_NINJA_FIRE);

	m_Shots += 5;
	m_pClosest = pClosest;

	return EActivation::REPLACE_SHOT;
}

void CGunSkill::Update()
{
	if(m_Shots > 0 && m_pCharacter->IsSeeker())
	{
		const vec2 Pos = m_pCharacter->GetPos();

		if(m_pClosest == nullptr)
			return;

		const vec2 Direction = normalize(m_pClosest->GetPos() - Pos);
		const vec2 ProjStartPos = Pos + Direction * m_pCharacter->GetProximityRadius() * 0.75;

		new CProjectile(
			m_pCharacter->GameWorld(),
			WEAPON_GUN, // Type
			m_pCharacter->GetPlayer()->GetCid(), // Owner
			ProjStartPos, // Pos
			Direction, // Dir
			PROJECTILE_LIFE_TICKS, // Span
			false, // Freeze
			false, // Explosive
			-1, // SoundImpact
			m_pClosest->GetPos() - Pos // InitDir
		);

		GameServer()->CreateSound(Pos, SOUND_GUN_FIRE); // NOLINT(clang-analyzer-unix.Malloc)

		m_Shots--;
	}
}
