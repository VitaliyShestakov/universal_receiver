//---------------------------------------------------------------------------


#pragma hdrstop

#include "mLogger.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma classgroup "Vcl.Controls.TControl"
#pragma resource "*.dfm"
TDataModule1 *DataModule1;
//---------------------------------------------------------------------------
__fastcall TDataModule1::TDataModule1(TComponent* Owner)
	: TDataModule(Owner)
{
}
//---------------------------------------------------------------------------
void TDataModule1::SaveLog(UnicodeString msg, unsigned char lvl)
{
	msg = UnicodeString(FormatDateTime("dd.mm.yyyy hh:nn:ss", Now())) + "\t" + msg + "\n";

	if (lvl != 0 && lvl <= LogLevel) {

		int iFileHandle;
		try{

		int iFileSize;

		if (FileExists(ALogFile)) {
		   iFileHandle = FileOpen(ALogFile, fmOpenWrite);
		} else {iFileHandle = FileCreate(ALogFile);}

		iFileSize = FileSeek(iFileHandle, 0, 2);

		if (iFileSize >= FileSizeLog) {
			FileClose(iFileHandle);
			RenameFile(ALogFile, ChangeFileExt(ALogFile, FormatDateTime("yyyymmddhhnnss", Now())+".log"));
			iFileHandle = FileCreate(ALogFile);
		}

		FileWrite(iFileHandle, AnsiString(msg).c_str(), AnsiString(msg).Length());
		FileClose(iFileHandle);


//		fprintf(logFile, AnsiString(msg).c_str());

			}
	catch(const Exception& e)
	{
	DataModule1->logFile =  fopen(AnsiString(DataModule1->ALogFile).c_str(), "a+");
	fprintf(logFile, AnsiString(e.Message).c_str());
	fclose(logFile);
	}

	}
}