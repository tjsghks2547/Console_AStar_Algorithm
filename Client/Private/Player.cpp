#include "Player.h"
#include "Device.h"
#include "GameInstance.h"
#include "PlayerTail.h"
#include "Client_Defines.h"
#include "Collider.h"
#include "Game_Over.h"
#include "Navigation.h"



CPlayer::CPlayer()
{
	name = "Player";
}

HRESULT CPlayer::Initialize(GAME_OBJECT_DESC* _desc)
{
	__super::Initialize(_desc);	
	
	Ready_Components();

	image = "@";
	m_pTransform->Set_Position(1.f, 1.f);
	
	const int length = static_cast<int>(strlen(image));

	m_pTransform->Set_Size({ length ,1 });


	m_pNavigation = m_pGameInstance->Get_Navigation()->Clone(); // 셀의 정보 다 가져온것 
	m_pNavigation->Find_CurrentCell(m_pTransform->Get_Position()); 

	m_pNavigation->Start_Astar(16);

	return S_OK;
}

void CPlayer::Priority_Update(float _fTimeDelta)
{


	// W 누르면서 D 누르면 왼쪽에서 오른쪽으로 바로 전환되네
	// 이거 나중에 막기
	

}

void CPlayer::Update(float _fTimeDelta)
{

#pragma region 이전 플레이어 코드
	//m_vPrePos = m_pTransform->Get_Position();	
	//m_iPreDir = m_iCurrentDir; 



	//// 여기서 움직이기 
	//if (GetKeyState('W') & 0x8000 
	//	&& m_iPreDir != PlayerDir::GO_DOWN
	//	&& !(GetKeyState('A') & 0x8000)
	//	&& !(GetKeyState('D') & 0x8000)
	//	&& !(GetKeyState('S') & 0x8000))
	//{
	//	m_iCurrentDir = PlayerDir::GO_UP;
	//}


	//if (GetKeyState('S') & 0x8000
	//	&& m_iPreDir != PlayerDir::GO_UP
	//	&& !(GetKeyState('A') & 0x8000)
	//	&& !(GetKeyState('D') & 0x8000)
	//	&& !(GetKeyState('W') & 0x8000))
	//{
	//	m_iCurrentDir = PlayerDir::GO_DOWN;
	//}


	//if(GetKeyState('D') & 0x8000 
	//	&& m_iPreDir != PlayerDir::GO_LEFT
	//	&& !(GetKeyState('A') & 0x8000)
	//	&& !(GetKeyState('S') & 0x8000)
	//	&& !(GetKeyState('W') & 0x8000))
	//{
	//	m_iCurrentDir = PlayerDir::GO_RIGHT;
	//}


	//if (GetKeyState('A') & 0x8000 
	//	&& m_iPreDir != PlayerDir::GO_RIGHT
	//	&& !(GetKeyState('W') & 0x8000)
	//	&& !(GetKeyState('S') & 0x8000)
	//	&& !(GetKeyState('D') & 0x8000))
	//{
	//	m_iCurrentDir = PlayerDir::GO_LEFT;
	//}


	//if (!m_bGameEnd)
	//{
	//	switch (m_iCurrentDir)
	//	{
	//	case PlayerDir::GO_RIGHT:
	//		m_pTransform->Go_Right(_fTimeDelta);
	//		break;

	//	case PlayerDir::GO_LEFT:
	//		m_pTransform->Go_Left(_fTimeDelta);
	//		break;

	//	case PlayerDir::GO_UP:
	//		m_pTransform->Go_Up(_fTimeDelta);
	//		break;

	//	case PlayerDir::GO_DOWN:
	//		m_pTransform->Go_Down(_fTimeDelta);
	//		break;
	//	}
	//}

#pragma endregion 

	m_fTimeDeltaAcc += _fTimeDelta;


	if(m_fTimeDeltaAcc >0.3f)
	{
		vector<CCell*>& vecCell = m_pNavigation->Get_vecCell();
	
		Vector2 CurPosition = m_pNavigation->Move_Astar(vecCell[16]->Get_Position());
		m_pTransform->Set_Position(CurPosition.x , CurPosition.y);	 // 아 여기 astar 끝나면 쓰레기값 넘어와서 문제내
		
	
		m_fTimeDeltaAcc = 0.f;
	}
		

	
	
	


}

void CPlayer::Late_Update(float _fTimeDelta)
{

	m_pGameInstance->Add_RenderGroup(RENDER_GROUP::RG_ACTOR, this);

}

HRESULT CPlayer::Render()
{
	Vector2 ScreenSize = m_pDevice->Get_ScreenSize();


	// 화면에 그릴 문자열 길이 ( x가 가로 , y가 세로 )
	const int length = static_cast<int>(strlen(image));
	const int index = (ScreenSize.x * m_pTransform->Get_Position().y) + m_pTransform->Get_Position().x;

	for (int i = 0; i < length; ++i)
	{
		/*if (m_pTransform->Get_Position().x + i <0
			|| (m_pTransform->Get_Position().x + i) > ScreenSize.x
			|| (m_pTransform->Get_Position().y) + i < 0)
			continue;*/

	
		m_pDevice->Get_Frame()->charInfoArray[index + i].Char.AsciiChar = image[i];
		m_pDevice->Get_Frame()->charInfoArray[index + i].Attributes = (WORD)Color::Red;
	}

	return S_OK;
}

HRESULT CPlayer::Ready_Components()
{
	m_pCollider = CCollider::Create(this);
	m_mapComponents.emplace(TEXT("Com_Collider"), m_pCollider);


	

	//m_pColliderCom->Set_Collider_Name("Player");
	//m_pGameInstance->Add_ObjCollider(GROUP_TYPE::PLAYER, this);

	return S_OK;
}

void CPlayer::OnCollisionEnter(CGameObject* _pOther)
{
	//if(_pOther->Get_Name() == "Wall")
	//{
	//	// 여기서 게임종료 
	//	m_pGameInstance->Add_GameObject_To_Layer(LEVEL_STAGE_1, TEXT("UI"), CGame_Over::Create(),nullptr);
	//	m_bGameEnd = true; 

	//}




	int a = 4;
}

void CPlayer::OnCollision(CGameObject* _pOther)
{

	int a = 4;
}

void CPlayer::OnCollisionExit(CGameObject* _pOther)
{
	int a = 4; 
}



CPlayer* CPlayer::Create(GAME_OBJECT_DESC* _desc)
{
	CPlayer* pInstance = new CPlayer();

	if(FAILED(pInstance->Initialize(_desc)))
	{
		MSG_BOX("Failed to Created : Player");
		__debugbreak();
	}

	return pInstance;
}


void CPlayer::Free()
{

	// 삭제하고 한번더 삭제되서 문제가 발생함
	//m_pGameInstance->Sub_GameObject_To_Layer(m_pGameInstance->Get_CurrentLevelIndex(), TEXT("BackGround"), this);	
	//m_pGameInstance->Sub_ObjCollider(GROUP_TYPE::PLAYER, this);			


	//int size = m_dequeTail.size();
	//// 꼬리 다 정리해야함
	//for(int i=0; i< size; i++)
	//{
	//	m_dequeTail[i]->Free();
	//}

	//m_pGameInstance->Sub_ObjCollider(GROUP_TYPE::PLAYER, this); 
	m_pGameInstance->Sub_GameObject_To_Layer(m_pGameInstance->Get_CurrentLevelIndex(), TEXT("Player"), this);


	__super::Free();

	delete this; 
}

