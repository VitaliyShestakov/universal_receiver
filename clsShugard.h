//---------------------------------------------------------------------------

#ifndef clsShugardH
#define clsShugardH
#include <vcl.h>
#include <IdBaseComponent.hpp>
#include <IdComponent.hpp>
#include <IdCustomTCPServer.hpp>
#include <IdTCPServer.hpp>
#include <Data.DB.hpp>
#include <Data.Win.ADODB.hpp>

//---------------------------------------------------------------------------
class TShugard 
{
private:        // User declarations
	int
		prefix       		//префикс, всегда должен быть 5
		,receiverNumber		//номер приемника
		,receiverLine		//номер входящей линии
		,group				//группа или раздел
		,zone;				//номер зоны
	AnsiString
		acc		            //номер абонента(аккаунт)
		,eventType			//квалификатор события(1,3 или E,R) 
		,eventCode;			//
	UnicodeString provider;
	TIdTCPServer *IdTCPServer;
	TADOQuery *ADOQuery;
	int base_offset, account_digits;
	void __fastcall tcpReadString(TIdContext *);
public:         // User declarations
	TShugard(int, int, int, UnicodeString);
	~TShugard(void);
	int parceShugardString(AnsiString);
};
//---------------------------------------------------------------------------
#endif
