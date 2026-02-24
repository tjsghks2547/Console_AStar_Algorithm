#pragma once

#include "Engine_Defines.h"
#include "Engine_Typedef.h"
#include "Engine_Macro.h"
#include "Cell.h"

BEGIN(Engine)

class CAstarMgr
{
private:
	CAstarMgr();
	~CAstarMgr(); 

public:
	virtual HRESULT Initialize(); 
	void Start_Astar(); 
	void Move_Astar(); 

private:
	vector<CCell*> m_vecCell;	

public:
	static CAstarMgr* Create(); 
	virtual void Free(); 

};

END