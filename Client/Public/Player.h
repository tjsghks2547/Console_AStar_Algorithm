#pragma once

#include "GameObject.h"	


enum PlayerDir
{
	NONE = -1,
	GO_RIGHT,
	GO_LEFT,
	GO_UP,
	GO_DOWN,
};

BEGIN(Engine)
class CCollider;
class CNavigation; 
END


class CPlayer final: public CGameObject
{
private:
	CPlayer();
	virtual ~CPlayer() = default;



public:
	
	virtual HRESULT Initialize(GAME_OBJECT_DESC* _desc) override;


	virtual void Priority_Update(float _fTimeDelta) override;
	virtual void Update(float _fTimeDelta) override;
	virtual void Late_Update(float _fTimeDelta) override;
	virtual HRESULT Render() override;


public:
	HRESULT Ready_Components();

	virtual void OnCollisionEnter(CGameObject* _pOther) override;
	virtual void OnCollision(CGameObject* _pOther) override;
	virtual void OnCollisionExit(CGameObject* _pOther) override;


private:
	int m_iPreDir = -1; 
	int m_iCurrentDir = -1; 

	float m_fTimeDeltaAcc = 0.f; 
	Vector2 m_vPrePos = { 0,0 };
	CCollider* m_pCollider = nullptr; 
	CNavigation* m_pNavigation = nullptr; 

	



public:
	static CPlayer* Create(GAME_OBJECT_DESC* _desc = nullptr);
	virtual void Free() override; 



};



