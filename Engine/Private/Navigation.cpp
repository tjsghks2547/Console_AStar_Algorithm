#include "Navigation.h"
#include "Cell.h"


CNavigation::CNavigation()
{

}

CNavigation::CNavigation(const CNavigation& Prototype)
	:m_vecCell(Prototype.m_vecCell)
	,m_vecCellAbj(Prototype.m_vecCellAbj)
{
}


CNavigation::~CNavigation()
{

}





HRESULT CNavigation::Initialize()
{
	// 여기서 인접 Cell 설정하기 
	m_vecCellAbj.resize(m_vecCell.size());


	int index = 0;

	for(int i=0; i<m_vecCell.size(); i++)
	{
		for (int j = 0; j < m_vecCell.size(); j++)
		{
			if (m_vecCell[i] == m_vecCell[j])
				continue;
			
			// 위 
			if (m_vecCell[i]->Get_Position().y - 1 == (m_vecCell[j]->Get_Position().y)
				&& m_vecCell[i]->Get_Position().x == m_vecCell[j]->Get_Position().x)
			{
				m_vecCellAbj[i].push_back(m_vecCell[j]);
			}


			// 아래
			else if (m_vecCell[i]->Get_Position().y + 1 == (m_vecCell[j]->Get_Position().y)
				&& m_vecCell[i]->Get_Position().x == m_vecCell[j]->Get_Position().x)
			{
				m_vecCellAbj[i].push_back(m_vecCell[j]);
			}


			// 왼쪽
			else if (m_vecCell[i]->Get_Position().y == (m_vecCell[j]->Get_Position().y)
				&& m_vecCell[i]->Get_Position().x - 1 == m_vecCell[j]->Get_Position().x)
			{
				m_vecCellAbj[i].push_back(m_vecCell[j]);
			}

			// 오른쪽 
			else if (m_vecCell[i]->Get_Position().y == (m_vecCell[j]->Get_Position().y)
				&& m_vecCell[i]->Get_Position().x + 1 == m_vecCell[j]->Get_Position().x)
			{
				m_vecCellAbj[i].push_back(m_vecCell[j]);
			}
		}
	}


	return S_OK;	
}


void CNavigation::Start_Astar(int _iGoalIndex)
{
	Clear_Astar(); 


	m_iStartIndex = m_iCurrentCellIndex; 

	if (m_iStartIndex == _iGoalIndex)
		return; 


	if (Make_Route(m_iStartIndex, _iGoalIndex))
		MakeBestList(m_iStartIndex, _iGoalIndex);


	int a = 4; 


}

Vector2 CNavigation::Move_Astar(Vector2 _GoalPosition)
{
	if (!m_BestList.empty())
	{
		int Position_x = m_BestList[0]->Get_Position().x;
		int Position_y = m_BestList[0]->Get_Position().y;

		Vector2 Position = { Position_x ,Position_y };
		
		m_BestList.pop_front();

		return Position;
	}


	else
	{
		return _GoalPosition;
	}

	int a = 4;
}

void CNavigation::Add_Cell(void* pDesc)
{
	if (pDesc == nullptr)
	{
		__debugbreak();
	}

	CCell::Cell_Info* pCell_Info = static_cast<CCell::Cell_Info*>(pDesc);

	CCell* pCell = CCell::Create(pCell_Info);

	m_vecCell.push_back(pCell);

}

void CNavigation::Clear_Astar()
{
	for (auto& iter : m_vecCell)
	{
		iter->Set_gValue(INT_MAX);
		iter->Set_ParentIndex(-1);	
	}
	//m_OpenList.clear();
	//m_CloseList.clear();
	m_BestList.clear();
}

int CNavigation::Find_CurrentCell(Vector2 _vPos)
{
	for(int i=0; i<m_vecCell.size(); i++)
	{
		if (m_vecCell[i]->Get_Position().x == _vPos.x
			&& m_vecCell[i]->Get_Position().y == _vPos.y)
		{
			m_iCurrentCellIndex = i;
			return 0;
		}
	}

	__debugbreak();
	return -1;
}

bool CNavigation::Make_Route(int iStartIndex, int iGoalIndex)
{
	priority_queue<NodeInfo, vector<NodeInfo>,PQCompare> OpenQueue;

	NodeInfo node;

	node.index = iStartIndex; 
	node.g_Cost.x = 0;
	node.g_Cost.y = 0;
	node.Cost = 0; 

	OpenQueue.push(node);
	
	m_ClosedList.clear();
	
	
	while(!OpenQueue.empty())
	{
		// 여기서 계산하고 맨 위에거 가져온거 
		int CurIndex = OpenQueue.top().index;
		int Cur_gCoost_x = OpenQueue.top().g_Cost.x;
		int Cur_gCoost_y = OpenQueue.top().g_Cost.y;

		OpenQueue.pop();


		if (CheckClose(CurIndex))
			continue;

		if (CurIndex == iGoalIndex)
			return true; 
			

		m_ClosedList.push_back(CurIndex);	

		//여기서 이제 다시 오픈리스트에 넣고 계산하기 
		for (auto& pCell : m_vecCellAbj[CurIndex])
		{
			if (!CheckClose(pCell->Get_Index()) && pCell->Get_Option() != 1) // 장애물 체크 
			{
				//if (iGoalIndex == pCell->Get_Index())
				//{
				//	pCell->Set_ParentIndex(CurIndex); 
				//	return true; 
				//}

				//여기서 계산하기 (나중에 함수화하기) 
				int gCost_x = abs(m_vecCell[CurIndex]->Get_Position().x - pCell->Get_Position().x) + Cur_gCoost_x;
				int gCost_y = abs(m_vecCell[CurIndex]->Get_Position().y - pCell->Get_Position().y) + Cur_gCoost_y;

				int hCost_x = abs(m_vecCell[iGoalIndex]->Get_Position().x - pCell->Get_Position().x);
				int hCost_y = abs(m_vecCell[iGoalIndex]->Get_Position().y - pCell->Get_Position().y);

				// 여기서도 g_value가 더 낮다면을 가정해야함 
				if ((gCost_x + gCost_y) < pCell->Get_gValue())
				{
					pCell->Set_ParentIndex(CurIndex);
					pCell->Set_gValue(gCost_x + gCost_y);

					int fResult = gCost_x + gCost_y + hCost_x + hCost_y;

					NodeInfo node;
					node.index = pCell->Get_Index();
					node.Cost = fResult;
					node.g_Cost.x = gCost_x;
					node.g_Cost.y = gCost_y;
					
					OpenQueue.push(node);
				}
			}
		}
	}

	//if (OpenQueue.empty()) // 갈 수 없음을 의미. 
	//	return false;

	return false; 
}

void CNavigation::MakeBestList(int iStartIndex, int iGoalIndex)
{
	m_BestList.push_front(m_vecCell[iGoalIndex]);

	int iRouteIndex = m_vecCell[iGoalIndex]->Get_ParentIndex();

	while (true)
	{
		if (iStartIndex == iRouteIndex)
			break;
		m_BestList.push_front(m_vecCell[iRouteIndex]);

		iRouteIndex = m_vecCell[iRouteIndex]->Get_ParentIndex();	
	}
}

bool CNavigation::CheckOpen(int _iIndex)
{

	return false;
}

bool CNavigation::CheckClose(int _iIndex)
{
	for (auto& iCloseIndex : m_ClosedList)
	{
		if (_iIndex == iCloseIndex)
			return true;
	}

	return false;
}

CNavigation* CNavigation::Create()
{
	CNavigation* pInstance = new CNavigation();

	return pInstance;
}

CNavigation* CNavigation::Clone()
{
	CNavigation* pInstance = new CNavigation(*this);

	return pInstance;
}




void CNavigation::Free()
{
	for(auto& iter : m_vecCell)
	{
		iter->Free(); 
	}

	m_vecCell.clear();
	m_vecCellAbj.clear();
	


	delete this; 
}

