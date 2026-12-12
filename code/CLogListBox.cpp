#include "stdafx.h"
#include "CLogListBox.h"


// MAG 261020 add version with Time Stamp
int
CLogListBox::AddStringTS(LPCTSTR lpszItem)
{
	CString cs;
	CTime tnow;

	tnow = CTime::GetCurrentTime();	// time format based on GetDTS() function
	cs.Format(L"%02d/%02d/%02d %02d:%02d:%02d %s", tnow.GetMonth(), tnow.GetDay(), tnow.GetYear() - 2000, tnow.GetHour(), tnow.GetMinute(), tnow.GetSecond(),lpszItem);

	return AddString(lpszItem);  // call regular AddString
}


int
CLogListBox::AddString(LPCTSTR lpszItem)
{
	if (logReport.is_open()) {
		logReport << CT2A(lpszItem) << std::endl;
		logLineCounter++;
		if (logLineCounter > 10) logReport.flush();
	}

	return CListBox::AddString(lpszItem);
}


int
CLogListBox::AddString(char *lpszItem)
{
	CString lpstr;
	if (lpszItem == nullptr) return 0;
	if (logReport.is_open()) {
		logReport << lpszItem << std::endl;
		logLineCounter++;
		if (logLineCounter > 10) logReport.flush();
	}
	lpstr = lpszItem;

	return CListBox::AddString(lpstr);
}


int 
CLogListBox::SetLogName(CString ln)
{
	CString cs1;
	int lc = 0;

	logReport.open(ln);

	if (logReport.is_open() != 1) {
		cs1.Format(L"ERROR: Could not set status log to: '%s'",ln.GetBuffer());
		CListBox::AddString(cs1);
		CListBox::AddString(L"Status text is not being saved.");
		return 0;
	}

	logName = ln;

	// write any lines already in window
	lc = GetCount();
	for (int i = 0; i < lc; i++){
		GetText(i, cs1);
		logReport << CT2A(cs1) << std::endl;
	}

	cs1.Format(L"Note: Status log saved to: '%s'", ln.GetBuffer());
	AddString(cs1);

	return 1;
}
