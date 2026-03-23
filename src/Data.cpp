 /*
============================================================================
 Name        : Data.cpp
 Author      :
 Version     :
 Copyright   : Your copyright notice
 Description : CData implementation
============================================================================
*/

#include "Data.h"
 
CData::CData() 
{	
	// No implementation required
} 

 
CData::~CData()
{
}

CData* CData::NewLC()
{
	CData* self = new (ELeave)CData();
	CleanupStack::PushL(self);
	self->ConstructL();
	return self;
}

CData* CData::NewL()
{
	CData* self=CData::NewLC();
	CleanupStack::Pop(); // self;
	return self;
}

 

void CData::ConstructL()
{
}


	
