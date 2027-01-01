#ifndef INSTA_SERVER_GAMEMODES_VANILLA_HIDE_AND_SEEK_DEBUFFS_DEBUFF_H
#define INSTA_SERVER_GAMEMODES_VANILLA_HIDE_AND_SEEK_DEBUFFS_DEBUFF_H

class CCharacter;
class CTuningParams;

namespace protocol7
{
	struct CNetObj_Character;
}

class CBaseDebuff
{
public:
	virtual ~CBaseDebuff() = 0;

	void Start();
	void OnTick();
	bool IsExpired() const;
	void Finish();

	virtual void ModifyTuning(CTuningParams &Tuning) const {}
	virtual void ModifySnap(int SnappingClient, struct CNetObj_DDNetCharacter &Snap) const {}
	virtual void ModifySnap(int SnappingClient, struct CNetObj_Character &Snap) const {}
	virtual void ModifySnap(int SnappingClient, struct protocol7::CNetObj_Character &Snap) const {}

protected:
	CBaseDebuff(CCharacter *pCharacter, int DurationSeconds);

	virtual void OnApply() {}
	virtual void Update() {}
	virtual void OnRemove() {}

	class CGameContext *GameServer() const;
	class CConfig *Config() const;

	CCharacter *m_pCharacter;

private:
	int m_DurationSeconds;
	int m_EndTick = 0;
};

#endif
