#include "pickup.h"

#include "skills/skill.h"

#include <generated/protocol.h>

#include <game/client/pickup_data.h>
#include <game/collision.h>
#include <game/mapitems.h>
#include <game/server/entities/character.h>
#include <game/server/entities/pickup.h>
#include <game/server/gamecontext.h>
#include <game/server/gamecontroller.h>
#include <game/server/player.h>

CHideAndSeekPickup::CHideAndSeekPickup(CGameWorld *pGameWorld, int Type, int SubType, int Layer, int Number, int Flags) :
	CPickup(pGameWorld, Type, SubType, Layer, Number, Flags),
	m_SubType(SubType)
{
}

void CHideAndSeekPickup::Reset()
{
	m_MarkedForDestroy = true;
}

void CHideAndSeekPickup::Tick()
{
	if(m_Taken)
		return;

	CEntity *pEnt;
	if(GameWorld()->FindEntities(m_Pos, GetProximityRadius() + ms_CollisionExtraSize, &pEnt, 1, CGameWorld::ENTTYPE_CHARACTER))
	{
		CCharacter *pChr = static_cast<CCharacter *>(pEnt);
		if(pChr == nullptr)
			return;

		if(pChr->GetWeaponGot(m_SubType))
			return;

		CPlayer *pPlayer = pChr->GetPlayer();
		if(pPlayer == nullptr)
			return;

		if(m_SubType == WEAPON_LASER && !pChr->IsSeeker())
			return;
		if(m_SubType == WEAPON_SHOTGUN && pChr->IsSeeker())
			return;

		CPickup::Tick();
		ISkill *pSkill = pChr->GetSkill(m_SubType);
		if(pSkill)
			pSkill->Reload(1);
		m_Taken = true;
	}
}

void CHideAndSeekPickup::TickPaused()
{
}

void CHideAndSeekPickup::Snap(int SnappingClient)
{
	if(!m_Taken)
		CPickup::Snap(SnappingClient);
}
