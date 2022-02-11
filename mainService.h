//---------------------------------------------------------------------------
#ifndef mainServiceH
#define mainServiceH
//---------------------------------------------------------------------------
#include <SysUtils.hpp>
#include <Classes.hpp>
#include <SvcMgr.hpp>
#include <vcl.h>
#include "clsShugard.h"
#include "IniFiles.hpp"
#include "mLogger.h"
//---------------------------------------------------------------------------
#define MAX_SECTIONS 10
//---------------------------------------------------------------------------
class TOTISuReciever : public TService
{
__published:    // IDE-managed Components
	void __fastcall ServiceExecute(TService *Sender);
private:        // User declarations
		UnicodeString  Sections[MAX_SECTIONS];
		TShugard *Serv[MAX_SECTIONS];
		int sec_count;
		TIniFile *ini;
	   //	TIdTCPServer *IdTCPServer1[MAX_SECTIONS];

public:         // User declarations
	__fastcall TOTISuReciever(TComponent* Owner);
	TServiceController __fastcall GetServiceController(void);

	friend void __stdcall ServiceController(unsigned CtrlCode);
};
//---------------------------------------------------------------------------
extern PACKAGE TOTISuReciever *OTISuReciever;
//---------------------------------------------------------------------------
#endif
