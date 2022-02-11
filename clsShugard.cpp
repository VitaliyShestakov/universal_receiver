//---------------------------------------------------------------------------

#pragma hdrstop

#include "clsShugard.h"
#include "mLogger.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)
//---------------------------------------------------------------------------
TShugard::TShugard(int p, int o, int a, UnicodeString prov)
{
	IdTCPServer = new TIdTCPServer();
	IdTCPServer->OnExecute = this->tcpReadString;
	IdTCPServer->DefaultPort = p;
	IdTCPServer->Active = true;
	base_offset = o;
	if(a == 0)
		a = 4;
	account_digits = a;
	if(account_digits > 4)
		base_offset = 0;

	prefix = 0;
	receiverNumber = 0;
	receiverLine = 0;
	acc = 0;
	group = 0;
	zone = 0;
	eventType = "";
	eventCode = "";
	provider = prov;
}
//---------------------------------------------------------------------------
TShugard::~TShugard(void)
{
	IdTCPServer->Active = false;
	IdTCPServer->Free();
}
//---------------------------------------------------------------------------
int TShugard::parceShugardString(AnsiString Str)
{
	AnsiString STRLog;
	int tmp_len;

	prefix = 0;
	receiverNumber = 0;
	receiverLine = 0;
	acc = "";
	group = 0;
	zone = 0;
	eventType = "";
	eventCode = "";
	tmp_len = account_digits;
	account_digits += (Str.Length() - 20); 

	DataModule1->SaveLog("Поступила строка "+Str+UnicodeString(Str.Length()), 3);
	prefix = Str.SubString(1, 1).ToInt();
	receiverNumber = Str.SubString(2, 2).ToInt();
	receiverLine = Str.SubString(4, 1).ToInt();

	//space = Str.SubString(5, 1).ToInt();//пробел
	//18 или 98 = Str.SubString(6, 2).ToInt();

	acc = Str.SubString(8, account_digits);// account_digits по умолчанию 4 цифры
	DataModule1->SaveLog("Result=" + acc,3);
	eventType = Str.SubString(8 + account_digits, 1);
	eventCode = Str.SubString(8 + account_digits + 1, 3);
	group = Str.SubString(12 + account_digits, 2).ToInt(); // index = 7 + account_digits + 1 + 3
	zone = Str.SubString(14 + account_digits, 3).ToInt(); // index = 7 + account_digits + 1 + 3 +2

	if(eventType == "1") 
		eventType = "E";

	if(eventType == "3")
		eventType = "R";

//	DataModule1->SaveLog("Строка обработана", 3);
	DataModule1->SaveLog("Распарсили: Type = '" + eventType + "'; Code = '" + eventCode + "'; Accaunt = '" + acc + "';", 3);

	account_digits = tmp_len;
	if (prefix == 5 && eventType != "" && eventCode != "" && acc != ""){
		DataModule1->SaveLog("Даем разрешение на запись в БД",3);
		return 1;
	}

	DataModule1->SaveLog("Запись в БД запрещена", 3);
	DataModule1->SaveLog("Распарсили: StartChar = '"+ AnsiString(prefix) +"' Type = '" + eventType + "' Code = '" + eventCode + "' Accaunt = '" + acc, 3);

	return 0;
}
//---------------------------------------------------------------------------
void __fastcall TShugard::tcpReadString(TIdContext *AContext)
{
	unsigned char
		ch,
		ack = 0x06,
		nuk = 0x15,
		UNDERSCORE = 0x5F,
		CR = 0x0D,
		LF = 0x0A,
		DC4 = 0x14;

	AnsiString Str;

	DataModule1->SaveLog("----------------'" + provider + "'----------------", 3);
	DataModule1->SaveLog("Начало приема данных от провайдера: '"+ provider +"'", 3);

	try {
		ch = AContext->Connection->IOHandler->ReadByte();

		DataModule1->SaveLog("СТАРТ СБОРА СТРОКИ ПО СИМВОЛАМ", 3);
		while (!((ch == UNDERSCORE) || (ch == CR) || (ch == LF) || (ch == DC4))) {
			Str = Str + AnsiString((char)ch);
			ch = AContext->Connection->IOHandler->ReadByte();
		}
		DataModule1->SaveLog("КОНЕЦ СБОРА СТРОКИ ПО СИМВОЛАМ", 3);

		DataModule1->SaveLog("СТРОКА: '" + Str + "' кол-во сиволов в строке: '" + UnicodeString(Str.Length()) + "'", 3);

		if (Str != "1011           @    ") { // eldes

			if (Str.Length() >= 20) { // correct surgard (may be)
				DataModule1->SaveLog("Начали парсить строку", 3);
				if (parceShugardString(Str)) {
					DataModule1->SaveLog("Распарсили строку", 3);
					AContext->Connection->IOHandler->Write(ack);

					DataModule1->SaveLog("Дали ответ приемнику", 3);

					CoInitialize(NULL);

					DataModule1->SaveLog("Синхронизируемся", 3);

					TADOStoredProc *ASP;

					DataModule1->SaveLog("Создаем объект доступа к БД", 3);

					ASP = new TADOStoredProc(NULL);
					try
					{
					DataModule1->SaveLog("Инициализировали объект доступа к БД", 3);

					ASP->ProcedureName = "receiver.p_newEventSurGard;1";
					ASP->ConnectionString = DataModule1->ConStr;

					DataModule1->SaveLog("Сформировали строку подключения", 3);
					DataModule1->SaveLog("Подключились к БД", 3);
					DataModule1->SaveLog("Подготовка данных для записи в БД", 3);

					ASP->Parameters->Clear();
					ASP->Parameters->CreateParameter(WideString("unit"), ftInteger, pdInput, AnsiString(base_offset+acc.ToInt()).Length(), OleVariant(AnsiString(base_offset+acc.ToInt())));
					ASP->Parameters->CreateParameter(WideString("event"), ftString, pdInput, (eventType+eventCode).Length(), OleVariant(eventType+eventCode));
					ASP->Parameters->CreateParameter(WideString("group"), ftSmallint, pdInput, AnsiString(group).Length(), OleVariant(group));
					ASP->Parameters->CreateParameter(WideString("zone"), ftSmallint, pdInput, AnsiString(zone).Length(), OleVariant(zone));
					ASP->Parameters->CreateParameter(WideString("provider"), ftString, pdInput, provider.Length(), OleVariant(provider));
					ASP->Parameters->CreateParameter(WideString("receiver"), ftSmallint, pdInput, AnsiString(receiverNumber).Length(), OleVariant(receiverNumber));
					ASP->Parameters->CreateParameter(WideString("line"), ftSmallint, pdInput, AnsiString(receiverLine).Length(), OleVariant(receiverLine));

					DataModule1->SaveLog("Пишем в БД", 3);

					ASP->ExecProc();

					DataModule1->SaveLog("Записали в БД", 3);
					}
					__finally{
					ASP->Free();
							 }
					DataModule1->SaveLog("Удаляем компонент", 3);

					CoUninitialize();
				} else {
					DataModule1->SaveLog("Не верная строка " + Str, 3);
					AContext->Connection->IOHandler->Write(nuk);
				}
			} else {
				DataModule1->SaveLog("Не верная длина строки " + Str, 3);
				AContext->Connection->IOHandler->Write(nuk);
			}
		} else {
			DataModule1->SaveLog("Проверка от модулей Eldes " + Str, 3);
			AContext->Connection->IOHandler->Write(ack);
		}
		DataModule1->SaveLog("конец приема данных", 3);
		DataModule1->SaveLog("", 3);
	}

	catch (Exception *ex) {
		DataModule1->SaveLog("!!!!!!!!!!!!!! Ошибка !!!!!!!!!!!!!!: " + ex->ToString(), 1);
		AContext->Connection->IOHandler->Write(nuk);
	}

}