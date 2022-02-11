//---------------------------------------------------------------------------

#ifndef mLoggerH
#define mLoggerH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <IOUtils.hpp>
#include <stdio.h>
//---------------------------------------------------------------------------
class TDataModule1 : public TDataModule
{
__published:	// IDE-managed Components 

private:	// User declarations
	AnsiString FLogFile;	// Файл для логирования
public:		// User declarations
	__property AnsiString ALogFile = {read = FLogFile, write = FLogFile};
	FILE *logFile;			// Дескриптор файла
	AnsiString ConStr;
	int FileSizeLog; 
	unsigned char LogLevel;	// Уровень логирования
	__fastcall TDataModule1(TComponent* Owner);
	void SaveLog(UnicodeString, unsigned char);
};
//---------------------------------------------------------------------------
extern PACKAGE TDataModule1 *DataModule1;
//---------------------------------------------------------------------------
#endif
