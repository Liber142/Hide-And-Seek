#include "grenade.h"

#include <base/math.h>
#include <base/vmath.h>

#include <engine/server.h>

#include <game/server/entities/character.h>
#include <game/server/gamecontext.h>
#include <game/server/gamecontroller.h>
#include <game/server/player.h>

#include <insta/server/entities/ddnet_pvp/vanilla_projectile.h>
#include <insta/server/gamemodes/vanilla/hide_and_seek/hide_and_seek.h>

CGrenadeSkill::CGrenadeSkill(const CPlayer &Player, int CooldownSeconds, int Weapon, int Ammo) :
	CBaseSkill(Player, CooldownSeconds, Weapon, Ammo)
{
}

CBaseSkill::EActivation CGrenadeSkill::Activate(CCharacter &Character, vec2 &Direction, vec2 &MouseTarget, vec2 &ProjStartPos)
{
	return EActivation::IGNORED;
}

void CGrenadeSkill::Update(CCharacter &Character)
{
}

bool CGrenadeSkill::OnCharacterTakeDamage(vec2 &Force, int &Dmg, int &From, CCharacter &Character)
{
	CPlayer *pDamager = Character.GameServer()->m_apPlayers[From];
	CPlayer *pVictim = Character.GetPlayer();
	if(pDamager && pVictim && pDamager->m_Seeker != pVictim->m_Seeker)
	{
		Character.Freeze(g_Config.m_SvGrenadeFreezeTime);
	}

	return true;
}
