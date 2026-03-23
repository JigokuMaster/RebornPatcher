//#define _LOGGING


/*
============================================================================
 Name        : Data.h
 Author      : 
 Version     :
 Copyright   : Your copyright notice
 Description : CData declaration
============================================================================
*/

#ifndef Data_H
#define Data_H

// INCLUDES
#include <e32std.h>
#include <e32base.h>

_LIT(KData_VERSION, "2.7");



class CData : public CBase
{
public: // Constructors and destructor

	~CData();

	static CData* NewL();
	static CData* NewLC();
	void Default();
private:
	CData();
	void ConstructL();
};

#endif // Data_H





