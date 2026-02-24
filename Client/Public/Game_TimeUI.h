
#pragma once

#include "GameObject.h"	


class CGame_TimeUI final : public CGameObject
{
private:
	CGame_TimeUI();
	virtual ~CGame_TimeUI() = default;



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

	void Set_Color_Green(bool _bOnOff) { m_bSetGreen = _bOnOff; }


private:
	bool m_bSetGreen = false;
	int m_iImage_Size = 6;

	vector<vector<char*>> m_vecImage; 
	
	int m_iTotalCount = 10;
	int m_iCounter = 10; 
	float m_fAccumulatedDeletatime = 0.f;


public:
	static CGame_TimeUI* Create(GAME_OBJECT_DESC* _desc = nullptr);
	virtual void Free() override;



};



