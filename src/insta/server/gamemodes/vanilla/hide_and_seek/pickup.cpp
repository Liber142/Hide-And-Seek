#include "pickup.h"

#include <game/server/entities/character.h>
#include <game/server/entities/pickup.h>

#include <generated/protocol.h>

#include <game/client/pickup_data.h>
#include <game/collision.h>
#include <game/mapitems.h>

static constexpr int PICKUP_PHYSICS_RADIUS = 14;

CHideAndSeekPickup::CHideAndSeekPickup(CGameWorld *pGameWorld, int Type, int SubType, int Layer, int Number, int Flags) :
	CPickup(pGameWorld, Type, SubType, Layer, Number, Flags &= PICKUP_PHYSICS_RADIUS)
{
}

void CHideAndSeekPickup::Reset()
{
	m_MarkedForDestroy = true;
}


void CHideAndSeekPickup::Tick()
{
	CPickup::Tick();

	CEntity *apEnts[MAX_CLIENTS];
	int Num = GameWorld()->FindEntities(m_Pos, GetProximityRadius() + ms_CollisionExtraSize, apEnts, MAX_CLIENTS, CGameWorld::ENTTYPE_CHARACTER);
	for(int i = 0; i < Num; ++i)
	{
		auto *pChr = static_cast<CCharacter *>(apEnts[i]);

		if(pChr && pChr->IsAlive())
		{
			if(m_Layer == LAYER_SWITCH && m_Number > 0 && !Switchers()[m_Number].m_aStatus[pChr->Team()])
				continue;
			// player picked us up, is someone was hooking us, let them go
			switch(m_Type)
			{
			default:
				this->Reset();
				break;
			};
		}
	}
}

void CHideAndSeekPickup::TickPaused()
{
}

void CHideAndSeekPickup::Snap(int SnappingClient)
{
	CPickup::Snap(SnappingClient);
}
