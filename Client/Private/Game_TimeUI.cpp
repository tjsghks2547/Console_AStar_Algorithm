#include "Game_TimeUI.h"
#include "Device.h"
#include "GameInstance.h"
#include "PlayerTail.h"
#include "Client_Defines.h"
#include "Collider.h"


CGame_TimeUI::CGame_TimeUI()
{
	name = "Exit";
}

HRESULT CGame_TimeUI::Initialize(GAME_OBJECT_DESC* _desc)
{
	__super::Initialize(_desc);


	Ready_Components();

	m_vecImage.resize(15);

	
	for (int i = 0; i < m_vecImage.size(); ++i)
	{
		m_vecImage[i].resize(m_iImage_Size);

		for (int j=0; j < m_iImage_Size; j++)
		{
			
			m_vecImage[i][j] = new char[50];
		}
	
	}

#pragma region 0~5 타이머 이미지

	strcpy_s(m_vecImage[0][0], 100, "   ___  ");
	strcpy_s(m_vecImage[0][1], 100, "  / _ \\ ");
	strcpy_s(m_vecImage[0][2], 100, " | | | |");
	strcpy_s(m_vecImage[0][3], 100, " | | | |");
	strcpy_s(m_vecImage[0][4], 100, " | |_| |");
	strcpy_s(m_vecImage[0][5], 100, "  \\___/ ");

	strcpy_s(m_vecImage[1][0], 100, "  __ ");
	strcpy_s(m_vecImage[1][1], 100, " /_ |");
	strcpy_s(m_vecImage[1][2], 100, "  | |");
	strcpy_s(m_vecImage[1][3], 100, "  | |");
	strcpy_s(m_vecImage[1][4], 100, "  | |");
	strcpy_s(m_vecImage[1][5], 100, "  |_|");

	strcpy_s(m_vecImage[2][0], 100, "  ___  ");
	strcpy_s(m_vecImage[2][1], 100, " |__ \\ ");
	strcpy_s(m_vecImage[2][2], 100, "    ) |");
	strcpy_s(m_vecImage[2][3], 100, "   / / ");
	strcpy_s(m_vecImage[2][4], 100, "  / /_ ");
	strcpy_s(m_vecImage[2][5], 100, " |____|");


	strcpy_s(m_vecImage[3][0], 100, "  ____  ");
	strcpy_s(m_vecImage[3][1], 100, " |___ \\ ");
	strcpy_s(m_vecImage[3][2], 100, "   __) |");
	strcpy_s(m_vecImage[3][3], 100, "  |__ < ");
	strcpy_s(m_vecImage[3][4], 100, "  ___) |");
	strcpy_s(m_vecImage[3][5], 100, " |____/ ");


	strcpy_s(m_vecImage[4][0], 100, " _  _   ");
	strcpy_s(m_vecImage[4][1], 100, " | || |  ");
	strcpy_s(m_vecImage[4][2], 100, " | || |_ ");
	strcpy_s(m_vecImage[4][3], 100, " |__   _|");
	strcpy_s(m_vecImage[4][4], 100, "    | |  ");
	strcpy_s(m_vecImage[4][5], 100, "    |_|  ");


	strcpy_s(m_vecImage[5][0], 100, "  _____ ");
	strcpy_s(m_vecImage[5][1], 100, " | ____|");
	strcpy_s(m_vecImage[5][2], 100, " | |__  ");
	strcpy_s(m_vecImage[5][3], 100, " |___ \\ ");
	strcpy_s(m_vecImage[5][4], 100, "  ___) |");
	strcpy_s(m_vecImage[5][5], 100, " |____/ ");
#pragma endregion 

#pragma region 6~10 타이머 이미지 
	strcpy_s(m_vecImage[6][0], 100, "    __  ");
	strcpy_s(m_vecImage[6][1], 100, "   / /  ");
	strcpy_s(m_vecImage[6][2], 100, "  / /_  ");
	strcpy_s(m_vecImage[6][3], 100, " | '_ \\ ");
	strcpy_s(m_vecImage[6][4], 100, " | (_) |");
	strcpy_s(m_vecImage[6][5], 100, "  \\___/ ");


	strcpy_s(m_vecImage[7][0], 100, "  ______ ");
	strcpy_s(m_vecImage[7][1], 100, " |____  |");
	strcpy_s(m_vecImage[7][2], 100, "     / / ");
	strcpy_s(m_vecImage[7][3], 100, "    / /  ");
	strcpy_s(m_vecImage[7][4], 100, "   / /   ");
	strcpy_s(m_vecImage[7][5], 100, "  /_/    ");

	strcpy_s(m_vecImage[8][0], 100, "   ___  ");
	strcpy_s(m_vecImage[8][1], 100, "  / _ \\ ");
	strcpy_s(m_vecImage[8][2], 100, " | (_) |");
	strcpy_s(m_vecImage[8][3], 100, "  > _ < ");
	strcpy_s(m_vecImage[8][4], 100, " | (_) |");
	strcpy_s(m_vecImage[8][5], 100, "  \\___/ ");

	strcpy_s(m_vecImage[9][0], 100, "   ___  ");
	strcpy_s(m_vecImage[9][1], 100, "  / _ \\ ");
	strcpy_s(m_vecImage[9][2], 100, " | (_) |");
	strcpy_s(m_vecImage[9][3], 100, "  \\__, |");
	strcpy_s(m_vecImage[9][4], 100, "    / / ");
	strcpy_s(m_vecImage[9][5], 100, "   /_/  ");

	strcpy_s(m_vecImage[10][0], 100, "  __  ___  ");
	strcpy_s(m_vecImage[10][1], 100, " /_ |/ _ \\ ");
	strcpy_s(m_vecImage[10][2], 100, "  | | | | |");
	strcpy_s(m_vecImage[10][3], 100, "  | | | | |");
	strcpy_s(m_vecImage[10][4], 100, "  | | |_| |");
	strcpy_s(m_vecImage[10][5], 100, "  |_|\\___/ ");

#pragma endregion 

	/*strcpy_s(Letter_image[0], 100, "  ___  ");
	strcpy_s(Letter_image[1], 100, " |__ \ ");
	strcpy_s(Letter_image[2], 100, "    ) |");
	strcpy_s(Letter_image[3], 100, "   / / ");
	strcpy_s(Letter_image[4], 100, "  / /_ ");
	strcpy_s(Letter_image[5], 100, " |____|");*/

	m_pTransform->Set_Position(82.f, 12.f);



	return S_OK;
}

void CGame_TimeUI::Priority_Update(float _fTimeDelta)
{





}

void CGame_TimeUI::Update(float _fTimeDelta)
{
	m_fAccumulatedDeletatime += _fTimeDelta; 

	if((int)m_fAccumulatedDeletatime <= m_iTotalCount)
	{
		m_iCounter = m_iTotalCount - (int)m_fAccumulatedDeletatime;	
	}

}	

void CGame_TimeUI::Late_Update(float _fTimeDelta)
{
	m_pGameInstance->Add_RenderGroup(RENDER_GROUP::RG_UI, this);
}


HRESULT CGame_TimeUI::Ready_Components()
{

	return S_OK;
}

void CGame_TimeUI::OnCollisionEnter(CGameObject* _pOther)
{


	int a = 4;
}

void CGame_TimeUI::OnCollision(CGameObject* _pOther)
{
	int a = 4;
}

void CGame_TimeUI::OnCollisionExit(CGameObject* _pOther)
{
	int a = 4;
}

HRESULT CGame_TimeUI::Render()
{
	Vector2 ScreenSize = m_pDevice->Get_ScreenSize();

	m_fAccumulatedDeletatime += *(m_pGameInstance->Get_DeltaTime_ptr());

	for (int image_i = 0; image_i < 6; image_i++)
	{
		// 화면에 그릴 문자열 길이 ( x가 가로 , y가 세로 )
		const int length = static_cast<int>(strlen(m_vecImage[m_iCounter][image_i]));
		const int index = (ScreenSize.x * (m_pTransform->Get_Position().y + image_i)) + m_pTransform->Get_Position().x;

		for (int i = 0; i < length; ++i)
		{
			if (m_pTransform->Get_Position().x + i <0
				|| (m_pTransform->Get_Position().x + i) > ScreenSize.x
				|| (m_pTransform->Get_Position().y) + i < 0)
				continue;


			m_pDevice->Get_Frame()->charInfoArray[index + i].Char.AsciiChar = (m_vecImage[m_iCounter][image_i])[i];
			m_pDevice->Get_Frame()->charInfoArray[index + i].Attributes = (WORD)Color::White;
		}
	}

	return S_OK;
}



CGame_TimeUI* CGame_TimeUI::Create(GAME_OBJECT_DESC* _desc)
{
	CGame_TimeUI* pInstance = new CGame_TimeUI();

	if (FAILED(pInstance->Initialize(_desc)))
	{
		MSG_BOX("Failed to Created : CGame_TimeUI");
		__debugbreak();
	}

	return pInstance;
}


void CGame_TimeUI::Free()
{
	__super::Free();


	for(auto& iter_vector : m_vecImage)
	{
		for(auto& iter : iter_vector)
		{
			delete[] iter;
		}
	}

	/*for (int i = 0; i < m_vecImage.size(); i++)
	{
		delete[] Letter_image[i];
	}*/


	delete this;
}