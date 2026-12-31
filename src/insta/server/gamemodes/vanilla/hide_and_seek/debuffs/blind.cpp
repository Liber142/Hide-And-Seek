#include "blind.h"

#include <engine/shared/protocol.h>

#include <game/collision.h>
#include <game/mapitems.h>
#include <game/server/entities/character.h>
#include <game/server/gamecontext.h>
#include <game/server/player.h>

CBlindDebuff::CBlindDebuff(CCharacter *pCharacter, int DurationSeconds) :
	CBaseDebuff(pCharacter, DurationSeconds)
{
}

void CBlindDebuff::ModifySnap(int SnappingClient, CNetObj_Character &Snap) const
{
	const CPlayer *pPlayer = m_pCharacter->GetPlayer();
	if(pPlayer == nullptr || pPlayer->GetCid() != SnappingClient)
		return;

	CCollision *pCol = GameServer()->Collision();
	const int Width = pCol->GetWidth();
	const int Height = pCol->GetHeight();

	int TargetX = -60 * 32;
	int TargetY = (Height + 60) * 32;

	const CTile *pFront = pCol->FrontLayer();
	if(pFront != nullptr)
	{
		const int Size = Width * Height;
		for(int i = 0; i < Size; i++)
		{
			if(pFront[i].m_Index == BLIND_TILE_INDEX)
			{
				TargetX = (i % Width) * 32 + 16;
				TargetY = (i / Width) * 32 + 16;
				break;
			}
		}
	}

	const int DeltaX = TargetX - Snap.m_X;
	const int DeltaY = TargetY - Snap.m_Y;

	Snap.m_X = TargetX;
	Snap.m_Y = TargetY;
	Snap.m_VelX = 0;
	Snap.m_VelY = 0;

	Snap.m_HookX += DeltaX;
	Snap.m_HookY += DeltaY;
	Snap.m_HookedPlayer = -1;
}

void CBlindDebuff::Update()
{
}
