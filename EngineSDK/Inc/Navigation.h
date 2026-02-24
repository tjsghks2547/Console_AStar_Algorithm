#pragma once

#include "Engine_Defines.h"
#include "Engine_Typedef.h"
#include "Engine_Macro.h"
#include "Cell.h"
#include "Component.h"
BEGIN(Engine)

class ENGINE_DLL CNavigation : public CComponent
{
public:
	struct NodeInfo
	{
		//레퍼런스,포인터,전방선언,
		//rtti를 구현하는 이유
		//weakptr 사용하는 이유와 lock의 이유 
		int index; 
		int Cost; 
		Vector2 g_Cost;
	};	
private:
	CNavigation();
	CNavigation(const CNavigation& Prototype);	
	~CNavigation(); 

public:
	virtual HRESULT Initialize(); 
	void Start_Astar(int _iGoalIndex); 
	Vector2 Move_Astar(Vector2 _GoalPosition);
	void Add_Cell(void* pDesc);
	void Clear_Astar();
	int Find_CurrentCell(Vector2 _vPos); 
	
	bool Make_Route(int iStartIndex, int iGoalIndex);

	void MakeBestList(int iStartIndex, int iGoalIndex);

	CNavigation* Get_Navigation() { return this;  }
	vector<CCell*>& Get_vecCell() { return m_vecCell; }

public:
	bool CheckOpen(int _iIndex);
	bool CheckClose(int _iIndex);

private:
	vector<CCell*>         m_vecCell;	
	vector<vector<CCell*>> m_vecCellAbj;

	
	list<int>  m_ClosedList;
	deque<CCell*> m_BestList; 


	int			m_iCurrentCellIndex = -1;
	int         m_iStartIndex = {};

private:
	struct PQCompare	
	{
		bool operator()(const NodeInfo& a, const NodeInfo& b) const
		{
			return a.Cost > b.Cost; // f가 작은 게 먼저 나오게 (min-heap)
		}
	};

public:
	static CNavigation* Create(); 
	virtual CNavigation* Clone();
	virtual void Free(); 

};

END