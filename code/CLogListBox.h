#pragma once
#include <afxwin.h>
#include <fstream>
// MAG 261007
// Create class
// Purpose: Create a logging list box for status window. Instantly saves to log file all lines written to ListBox
class CLogListBox :
    public CListBox
{
public:
    CLogListBox() { logLineCounter = 0; }
    int SetLogName(CString ln);
    int AddString(LPCTSTR lpszItem);
    int AddString(char* ip);
    int AddStringTS(LPCTSTR lpszItem);
    void CloseStream() { logReport.close(); };

private:
    std::ofstream	logReport;
    CString         logName;
    int             logLineCounter;
};

