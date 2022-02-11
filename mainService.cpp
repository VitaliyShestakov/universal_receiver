//---------------------------------------------------------------------------
#include "mainService.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"

TOTISuReciever *OTISuReciever;
//---------------------------------------------------------------------------
__fastcall TOTISuReciever::TOTISuReciever(TComponent* Owner)
	: TService(Owner)
{
	char cmdline[MAX_PATH] = {'\0'}; 

	TStringList *Secs;
	AnsiString str;
	Secs = new TStringList();

	AnsiString dbName, usrName, usrPass, dbHost;

	GetModuleFileName(GetModuleHandle(NULL), cmdline, MAX_PATH); 
	*strrchr(cmdline, '\\') = NULL;
	//Log = "";
	if (!FileExists(UnicodeString(cmdline)+"\\settings.ini", true)){
		Svcmgr::Application->Free();
	}
	ini = new TIniFile(AnsiString(cmdline)+"\\settings.ini");
	//LogFile = ini->ReadString("Global","log","C:\\TEMP\\otisureceiver.log");
	//LogLevel = ini->ReadInteger("Global","loglevel",1); // Уровень логирования: 0 - нет логирования, 1 - ошибки, 2 - предупреждения, 3 - дебагинг

	DataModule1->ALogFile = ini->ReadString("Global","log","C:\\TEMP\\receiverU.log");
	DataModule1->LogLevel = ini->ReadInteger("Global","loglevel",3); // Уровень логирования: 0 - нет логирования, 1 - ошибки, 2 - предупреждения, 3 - дебагинг
	DataModule1->FileSizeLog = ini->ReadInteger("Global", "FileSizeLog", 524288000);// размер файла при логирование по умолчанию 500 МБ
	if(DataModule1->ALogFile.Pos("\\\\") < 0){
		DataModule1->ALogFile = StringReplace(DataModule1->ALogFile,"\\","\\\\",TReplaceFlags()<<rfReplaceAll);
	}
	DataModule1->logFile =  fopen(AnsiString(DataModule1->ALogFile).c_str(), "a+");
	DataModule1->SaveLog("Инициализация", 3);

	dbName = ini->ReadString("Base","DBName","SOURCES");
	usrName = ini->ReadString("Base","User","reciever");
	usrPass = ini->ReadString("Base","Pass","reciever");
	dbHost = ini->ReadString("Base","Host","192.168.3.152");

	DataModule1->ConStr.sprintf("Provider=SQLOLEDB.1;APP=OTISReceiverCNord;Password=%s;Persist Security Info=True;User ID=%s;Initial Catalog=%s;Data Source=%s", usrPass.c_str(), usrName.c_str(), dbName.c_str(), dbHost.c_str());
	DataModule1->SaveLog("Строка подключения "+DataModule1->ConStr, 3);

	ini->ReadSections(Secs);
	sec_count = 0;
	for(int i = 0; i < Secs->Count; i++){
		if(Secs->Strings[i] != U"Base" && Secs->Strings[i] != U"Global"){
			Sections[sec_count] = Secs->Strings[i];
			sec_count++;
		}
	}


	//offset = ini->ReadInteger("Base","offset",0);
	//IdTCPServer1->DefaultPort = ini->ReadInteger("Global","port",15000);
	//ConnString.sprintf("Provider=SQLOLEDB.1;APP=OTISReceiverCNord;Password=%s;Persist Security Info=True;User ID=%s;Initial Catalog=%s;Data Source=%s", usrPass.c_str(), usrPass.c_str(), dbName.c_str(), dbHost.c_str());
}

void __stdcall ServiceController(unsigned CtrlCode)
{
	OTISuReciever->Controller(CtrlCode);
}

TServiceController __fastcall TOTISuReciever::GetServiceController(void)
{
	return (TServiceController) ServiceController;
}

//---------------------------------------------------------------------------
void __fastcall TOTISuReciever::ServiceExecute(TService *Sender)
{
	int port, offset, acc_off;
	try{
		for(int i = 0; i < sec_count; i++){
			port = ini->ReadInteger(Sections[i], "port", 15000 + i);
			offset = ini->ReadInteger(Sections[i], "offset", 0);
			acc_off = ini->ReadInteger(Sections[i], "account", 0);
			Serv[i] = new TShugard(port, offset, acc_off, Sections[i]);
		}
	 //	IdTCPServer1->Active = true;
		while (!Terminated)
			ServiceThread->ProcessRequests(true);
	}
	__finally {
		ini->~TIniFile();
    }
}
//---------------------------------------------------------------------------
