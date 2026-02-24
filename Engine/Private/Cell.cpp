#include "Cell.h"

CCell::CCell()
{
}

CCell::~CCell()
{
}

HRESULT CCell::Initialzie(void* pDesc)
{
    CCell::Cell_Info* pCell_Info = static_cast<CCell::Cell_Info*>(pDesc);

    m_position.x = pCell_Info->position.x;
    m_position.y = pCell_Info->position.y;

    m_iOption = pCell_Info->i_Option;
    m_iParentIndex = -1;
    m_iIndex = pCell_Info->iIndex;

    return S_OK;
}


CCell* CCell::Create(void* pDesc)
{
    CCell* pInstacne = new CCell();

    if(FAILED(pInstacne->Initialzie(pDesc)))
    {
        MSG_BOX("Failed to Created : Cell");
        delete pInstacne;
        
        __debugbreak();
    }
    
    return pInstacne;
}

void CCell::Free()
{



}