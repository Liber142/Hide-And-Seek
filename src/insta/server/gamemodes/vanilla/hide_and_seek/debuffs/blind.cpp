#include "blind.h"

#include <base/math.h>

#include <engine/shared/protocol.h>
#include <engine/shared/protocol7.h>

#include <game/collision.h>
#include <game/mapitems.h>
#include <game/server/entities/character.h>
#include <game/server/gamecontext.h>
#include <game/server/player.h>

CBlindDebuff::CBlindDebuff(CCharacter *pCharacter, int DurationSeconds) :
	CBaseDebuff(pCharacter, DurationSeconds),
	m_TargetPos(FindTargetPos())
{
}

template<typename TSnap>
void CBlindDebuff::ModifySnapImpl(int SnappingClient, TSnap &Snap) const
{
	if(m_pCharacter == nullptr)
		return;

	const CPlayer *pPlayer = m_pCharacter->GetPlayer();
	if(pPlayer == nullptr || pPlayer->GetCid() != SnappingClient)
		return;

	const int TargetX = round_to_int(m_TargetPos.x);
	const int TargetY = round_to_int(m_TargetPos.y);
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

void CBlindDebuff::ModifySnap(int SnappingClient, CNetObj_Character &Snap) const
{
	ModifySnapImpl(SnappingClient, Snap);
}

void CBlindDebuff::ModifySnap(int SnappingClient, protocol7::CNetObj_Character &Snap) const
{
	ModifySnapImpl(SnappingClient, Snap);
}

vec2 CBlindDebuff::FindTargetPos() const
{
	CCollision *pCol = GameServer()->Collision();
	const int Width = pCol->GetWidth();
	const int Height = pCol->GetHeight();

	vec2 TargetPos(-60.0f * 32.0f, (Height + 60) * 32.0f);

	const CTile *pFront = pCol->FrontLayer();
	if(pFront != nullptr)
	{
		const int Size = Width * Height;
		for(int i = 0; i < Size; i++)
		{
			if(pFront[i].m_Index == BLIND_TILE_INDEX)
			{
				TargetPos.x = (i % Width) * 32.0f + 16.0f;
				TargetPos.y = (i / Width) * 32.0f + 16.0f;
				break;
			}
		}
	}
	return TargetPos;
}

void CBlindDebuff::Update()
{
}
