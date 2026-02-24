#pragma once
#include "Engine_Defines.h"
#include "Engine_Macro.h"
#include "Engine_Typedef.h"
#include "Vector2.h"

BEGIN(Engine)

class CCell
{
public:
	struct Cell_Info  // 셀에 담을 내용
	{
		int i_Option;  // 갈 수 있는지 없는지
		Vector2 position;  // 자신의 위치 
		int iParentIndex;
		int iIndex; // 자신의 인덱스 
	};

private:
	CCell();
	~CCell();


public:
	HRESULT Initialzie(void* pDesc);
	_uint   Get_Option()   { return m_iOption; }
	Vector2 Get_Position() { return m_position; }
	void Set_ParentIndex(int _index) { m_iParentIndex = _index; }
	int  Get_ParentIndex() { return m_iParentIndex; }
	int     Get_Index() { return m_iIndex; }
	int  Get_gValue() { return m_gValue; }
	void Set_gValue(int _value) { m_gValue = _value; }

private:
	_uint   m_iOption;
	Vector2 m_position; 
	int     m_iParentIndex = 0; 
	int     m_iIndex = -1; 
	int     m_gValue = INT_MAX;	 



public:
	static CCell* Create(void* pDesc); 
	virtual void Free(); 


};

END