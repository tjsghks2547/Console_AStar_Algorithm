#include "Level_Stage_1.h"
#include "GameInstance.h"
#include "Client_Defines.h"
#include "Level_Logo.h"
#include "Device.h"
#include "Layer.h"

#pragma region UI 
#include "Game_TimeUI.h"
#pragma endregion 

#pragma region Actor include
#include "Player.h"
#include "Wall.h"
#include "Ground.h"
#include "TailPlus_Item.h"
#include "Monster_Tower.h"
#include "Boss_Monster.h"
#include "Attack_item.h"
#include "Cell.h"
#pragma endregion 

#include "Navigation.h"


using namespace Client;

CLevel_Stage_1::CLevel_Stage_1()
{


}

CLevel_Stage_1::~CLevel_Stage_1()
{


}

HRESULT CLevel_Stage_1::Initialize()
{

	Load_Map("Miro_Map.txt");


	if (FAILED(Ready_Layer_Player(TEXT("Player"))))
	{
		MSG_BOX("Failed to Ready Layer Player ");
		__debugbreak();
	}
	
	//if (FAILED(Ready_Layer_Structure(TEXT("Structure"))))
	//{
	//	MSG_BOX("Failed to Ready Layer Structure ");
	//	__debugbreak();
	//}
	//
	//if (FAILED(Ready_Layer_Item(TEXT("Item"))))
	//{
	//	MSG_BOX("Failed to Ready Layer Item ");
	//	__debugbreak();
	//}
	//
	//if (FAILED(Ready_Layer_Monster(TEXT("Monster"))))
	//{
	//	MSG_BOX("Failed to Ready Layer Monster ");
	//	__debugbreak();
	//}
	//
	//
	if (FAILED(Ready_Layer_UI(TEXT("UI"))))		
	{
		MSG_BOX("Failed to Ready Layer UI ");		
		__debugbreak();	
	}
	
	//m_pGameInstance->CheckGroup(GROUP_TYPE::PLAYER, GROUP_TYPE::TAIL);
	//m_pGameInstance->CheckGroup(GROUP_TYPE::PLAYER, GROUP_TYPE::BULLET);
	//m_pGameInstance->CheckGroup(GROUP_TYPE::PLAYER, GROUP_TYPE::MONSTER);
	//m_pGameInstance->CheckGroup(GROUP_TYPE::PLAYER, GROUP_TYPE::OBJECT);
	//
	//m_pGameInstance->CheckGroup(GROUP_TYPE::MONSTER, GROUP_TYPE::OBJECT);
	//m_pGameInstance->CheckGroup(GROUP_TYPE::MONSTER, GROUP_TYPE::BULLET);
	//m_pGameInstance->CheckGroup(GROUP_TYPE::MONSTER, GROUP_TYPE::MONSTER);
	//
	//m_pGameInstance->CheckGroup(GROUP_TYPE::OBJECT, GROUP_TYPE::BULLET);
	//
	//m_pGameInstance->CheckGroup(GROUP_TYPE::TAIL, GROUP_TYPE::BULLET);


	return S_OK;
}

Vector2 CLevel_Stage_1::GetRandomPos(int minX, int maxX, int minY, int maxY)
{
	return {
		minX + rand() % (maxX - minX + 1),
		minY + rand() % (maxY - minY + 1)
	};
}



void CLevel_Stage_1::Update(float _fTimeDelta)
{

	INPUT_RECORD record = (*m_pGameInstance->Get_MouseInputRecordPtr());
	DWORD readCount = (*m_pGameInstance->Get_MouseInputReadCount());

	//ReadConsoleInput(m_pGameInstance->Get_Handle(), &record, 1, &readCount);

	
	if(record.EventType == MOUSE_EVENT)
	{
		MOUSE_EVENT_RECORD mouse = record.Event.MouseEvent;	
		
		if (mouse.dwEventFlags == 0)  // 버튼 상태 변경 이벤트
		{
			if (mouse.dwButtonState & FROM_LEFT_1ST_BUTTON_PRESSED)
			{
				// 마우스 입력관련 
				int mouse_x = mouse.dwMousePosition.X;
				int mouse_y = mouse.dwMousePosition.Y;

				int a = 4;

				// 해당 좌표에 있는 땅을 제거하기 
				// 만약 해당 좌표에 이미 벽이 있다면 pass.

				CLayer* pLayer = m_pGameInstance->Find_Layer(LEVEL_STAGE_1, TEXT("Structure"));
				vector<class CGameObject*>& vecGameObject = pLayer->Get_GameObject_List();

				for (auto& iter : vecGameObject)
				{
					CTransform* pTransform = static_cast<CTransform*>(iter->Find_Component(TEXT("Com_Transform")));

					if (pTransform->Get_Position().x == mouse_x
						&& pTransform->Get_Position().y == mouse_y)
					{
						Event_DeleInfo* Info = new Event_DeleInfo();

						Info->iLevelIndex = m_pGameInstance->Get_CurrentLevelIndex();
						Info->strLayerTag = TEXT("Structure");

						m_pGameInstance->Add_DeleteObject(Info, iter);
					}

				}
			}
		}

	}






}



void CLevel_Stage_1::Late_Update()
{

	//여기서 렌더그룹에 넣는역할이였음. 



}

void CLevel_Stage_1::Load_Map(const char* filename)
{
	// 파일로드 
	// 최종 파일 경로 만들기 ("../Assets/filename")

	char path[2048] = {};
	sprintf_s(path, 2048, "../Map/%s", filename);

	// 파일 열기.
	FILE* file = nullptr;
	fopen_s(&file, path, "rt"); // 열기 실패하면 file에 nullptr가 들어감


	// 예외 처리 
	if (!file)
	{
		// 표준 오류 콘솔 활용
		std::cerr << "Failed to opent map file";

		// 디버스 모드에서 중단점으로 중단해주는 기능
		__debugbreak();
	}

	// 맵 읽기 

	// 맵 크기 파악 : File Position 포인터를 파일의 끝으로 이동 
	fseek(file, 0, SEEK_END);

	// 이 위치 읽기. 
	size_t fileSize = ftell(file);

	// File Position 처음으로 되돌리기.
	rewind(file);

	// 파일에서 데이터를 읽어올 버퍼 생성.
	char* data = new char[fileSize + 1]; // null 문자 때문에 +1


	// 데이터 읽기. 
	size_t readSize = fread(data, sizeof(char), fileSize, file);


	// Test: 읽어온 데이터 임시로 출력.  
	//std::cout << data; 


	// 읽어온 문자열을 분석(파싱-parcing)해서 출력.
	// 인덱스를 사용해 한문자씩 읽기. 

	int index = 0;

	// 객체를 생성할 위치 값
	Vector2 position;


	int cell_index = 0;

	while (true)
	{
		// 종료조건
		if (index >= fileSize)
		{
			break;
		}

		// 캐릭터 읽기
		char mapCharacter = data[index];
		++index;

		// 개행 문자 처리
		if (mapCharacter == '\n')
		{
			//std::cout << "\n"
			// y좌표는 하나 늘리고 , x 좌표 초기화
			++position.y;
			position.x = 0;
			continue;
		}

		/*
		 # : 벽 (Wall)
		 . : 바닥 (Ground)
		 p : 플레이어 (Player)
		 b : 박스(Box)
		 t : 타겟(Target)

		 */

		CCell::Cell_Info pCell_Info;
	
		 // 한 문자씩 처리
		switch (mapCharacter)
		{
		case '#':
			//std::cout << "#";
			m_pGameInstance->Add_GameObject_To_Layer(LEVEL_STAGE_1, TEXT("Structure"), CWall::Create(), &position);
			pCell_Info.i_Option = 1; // 갈 수 없는 곳 1
			pCell_Info.position.x = position.x;
			pCell_Info.position.y = position.y;
			pCell_Info.iIndex = cell_index;
			m_pGameInstance->Add_Cell(&pCell_Info);

			break;

		case '.':
			m_pGameInstance->Add_GameObject_To_Layer(LEVEL_STAGE_1, TEXT("Structure"), CGround::Create(), &position);
			
			pCell_Info.i_Option = 0; // 갈 수 있는곳 0
			pCell_Info.position.x = position.x;
			pCell_Info.position.y = position.y;
			pCell_Info.iIndex = cell_index;
			m_pGameInstance->Add_Cell(&pCell_Info);
			break;

		case '5':
		{
			int a = 4; 
		}
			//std::cout << "P";
			//플레이어도 이동가능함.
			//플레이어도 옮겨졌을 때 그 밑에 땅이 있어야함.

			//AddNewActor(new Player(position));
			//AddNewActor(new Ground(position));
			break;

		case 'b':
			//std::cout << "B";
			// 박스는 이동 가능함. 
			// 박스가 옮겨졌을 때 그 밑에 땅이 있어야함.
			//AddNewActor(new Box(position));
			//AddNewActor(new Ground(position));
			break;

		case 't':
			//std::cout << "T";
			//AddNewActor(new Target(position));
			//AddNewActor(new Ground(position));
			//targetScore++;
			break;

		default:
			break;
		}

		// x 좌표 증가 처리
		++position.x;

		cell_index++;
	}


	m_pGameInstance->Get_Navigation()->Initialize();


	// 사용한 버퍼 해제.
	delete[] data;


	// 파일이 정상적으로 열렸으면 닫기. 
	fclose(file);







}

HRESULT CLevel_Stage_1::Ready_Layer_Player(const wchar_t* pLayerTag)	
{

	m_pGameInstance->Add_GameObject_To_Layer(LEVEL::LEVEL_STAGE_1,
		pLayerTag,
		CPlayer::Create(),
		nullptr);

	return S_OK;
}

HRESULT CLevel_Stage_1::Ready_Layer_Item(const wchar_t* pLayerTag)
{
	/*m_pGameInstance->Add_GameObject_To_Layer(LEVEL::LEVEL_STAGE_1,
		pLayerTag,
		CTailPlus_Item::Create(),
		nullptr);*/


	return S_OK;	
}

HRESULT CLevel_Stage_1::Ready_Layer_Monster(const wchar_t* pLayerTag)
{

	m_pGameInstance->Add_GameObject_To_Layer(LEVEL::LEVEL_STAGE_1,
		pLayerTag,
		CBoss_Monster::Create(),	
		nullptr);

	return S_OK;	
}

HRESULT CLevel_Stage_1::Ready_Layer_UI(const wchar_t* pLayerTag)
{


	m_pGameInstance->Add_GameObject_To_Layer(LEVEL::LEVEL_STAGE_1,
		pLayerTag,
		CGame_TimeUI::Create(),
		nullptr);


	return S_OK;
}

HRESULT CLevel_Stage_1::Ready_Layer_Structure(const wchar_t* pLayerTag)
{

	//m_pGameInstance->Add_GameObject_To_Layer(LEVEL::LEVEL_STAGE_1,
	//	pLayerTag,
	//	CMonster_Tower::Create(),
	//	nullptr);


		
	return S_OK;
}


CLevel_Stage_1* CLevel_Stage_1::Create()
{
	CLevel_Stage_1* pInstance = new CLevel_Stage_1();

	if (FAILED(pInstance->Initialize()))
	{
		MSG_BOX("Failed to Created : Level_Stage_1");
		__debugbreak();
	}
	return pInstance;

}

void CLevel_Stage_1::Free()
{
	__super::Free();

	delete this;
}