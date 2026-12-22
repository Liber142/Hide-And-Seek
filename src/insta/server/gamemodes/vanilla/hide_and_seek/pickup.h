#ifndef GAME_SERVER_GAMEMODES_HIDE_AND_SEEK_PICKUP_H
#define GAME_SERVER_GAMEMODES_HIDE_AND_SEEK_PICKUP_H

#include <game/server/entities/pickup.h>

class CHideAndSeekPickup : public CPickup
{
public:
	static const int ms_CollisionExtraSize = 6;

	CHideAndSeekPickup(CGameWorld *pGameWorld, int Type, int SubType, int Layer, int Number, int Flags);

	void Reset() override;
	void Tick() override;
	void TickPaused() override;
	void Snap(int SnappingClient) override;

	int Type() const { return m_Type; }
	int Subtype() const { return m_Subtype; }

	bool MarkedForDestroy() { return m_MarkedForDestroy; }

private:
	int m_Type;
	int m_Subtype;
	int m_Flags;
};

#endif
