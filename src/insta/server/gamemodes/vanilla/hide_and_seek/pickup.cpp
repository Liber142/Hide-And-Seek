#include "pickup.h"

#include <generated/protocol.h>

#include <game/client/pickup_data.h>
#include <game/collision.h>
#include <game/mapitems.h>
#include <game/server/entities/character.h>
#include <game/server/entities/pickup.h>

#include <game/server/player.h>
#include <game/server/gamecontext.h>
#include <game/server/gamecontroller.h>

CHideAndSeekPickup::CHideAndSeekPickup(CGameWorld *pGameWorld, int Type, int SubType, int Layer, int Number, int Flags) :
	CPickup(pGameWorld, Type, SubType, Layer, Number, Flags),
	m_Type(Type),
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

		
		if(m_SubType == WEAPON_LASER && !pPlayer->m_Seeker)
			return;
		if(m_SubType == WEAPON_SHOTGUN && pPlayer->m_Seeker)
			return;

		CPickup::Tick();
		GameServer()->m_pController->OnWeaponPickup(*pChr, m_SubType);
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
