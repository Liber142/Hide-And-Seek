#ifndef INSTA_SERVER_GAMEMODES_VANILLA_HIDE_AND_SEEK_PICKUP_H
#define INSTA_SERVER_GAMEMODES_VANILLA_HIDE_AND_SEEK_PICKUP_H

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

	bool MarkedForDestroy() { return m_MarkedForDestroy; }

	bool IsTaken() { return m_Taken; }
	void Respawn() { m_Taken = false; }

private:
	int m_SubType;
	bool m_Taken = false;
};

#endif
