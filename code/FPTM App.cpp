
// BACnet Test Module.cpp : Defines the class behaviors for the application.
//

// MAG 241028 Changelog for CalNEXT updates
// 241028 Add variable error bounds to FPvar class. 
//		Updated config file read and write. 
//		Updated RunTests()
//		TODO Enable multiple test lists (TRlist)
// 2411XX Added support for multiple sets of test lists (blocks) (XX == over appx 15 days)
// 241120 Add eventTime options
// <eventTime type="offset">xxx</>  xxx is time since start of script
// <eventTime type="interval">xxx</>  xxx is time since start previous event
// Notes and TODOs
// FPTM formulas - formulas are broken down into multiple steps where each step is a simple subset of the formula that can be easily parsed.

#include "stdafx.h"
#include <direct.h>	// for _getcwd
#include "FPTM App.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

CFPTMApp::CFPTMApp()
{
	// support Restart Manager
	m_dwRestartManagerSupportFlags = AFX_RESTART_MANAGER_SUPPORT_RESTART;

	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
	m_BACdlg = NULL;

	return;
}


CFPTMApp::~CFPTMApp()
{
	
}


// The one and only CBACnetTestModuleApp object
CFPTMApp theApp;


BOOL 
CFPTMApp::InitInstance()
{
	// InitCommonControlsEx() is required on Windows XP if an application
	// manifest specifies use of ComCtl32.dll version 6 or later to enable
	// visual styles.  Otherwise, any window creation will fail.
	INITCOMMONCONTROLSEX InitCtrls;
	InitCtrls.dwSize = sizeof(InitCtrls);
	// Set this to include all the common control classes you want to use
	// in your application.
	InitCtrls.dwICC = ICC_WIN95_CLASSES;
	InitCommonControlsEx(&InitCtrls);

	CWinApp::InitInstance();

	AfxEnableControlContainer();

	// Create the shell manager, in case the dialog contains
	// any shell tree view or shell list view controls.
	CShellManager *pShellManager = new CShellManager;

	// Activate "Windows Native" visual manager for enabling themes in MFC controls
	CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerWindows));

	// Standard initialization
	// If you are not using these features and wish to reduce the size
	// of your final executable, you should remove from the following
	// the specific initialization routines you do not need
	// Change the registry key under which our settings are stored
	// TODO: You should modify this string to be something appropriate
	// such as the name of your company or organization
	SetRegistryKey(_T("Local AppWizard-Generated Applications"));

	setlocale(LC_ALL, "");

	CFPTMDlg dlg;
	m_pMainWnd = &dlg;
	m_BACdlg = &dlg;	// MAG added

	INT_PTR nResponse = dlg.DoModal();
	if (nResponse == IDOK){
		// TODO: Place code here to handle when the dialog is
		// dismissed with OK
	} else if (nResponse == IDCANCEL){
		// TODO: Place code here to handle when the dialog is
		//  dismissed with Cancel
	} else if (nResponse == -1){
		TRACE(traceAppMsg, 0, "Warning: dialog creation failed, so application is terminating unexpectedly.\n");
		TRACE(traceAppMsg, 0, "Warning: if you are using MFC controls on the dialog, you cannot #define _AFX_NO_MFC_CONTROLS_IN_DIALOGS.\n");
	}

	// Delete the shell manager created above.
	if (pShellManager != NULL){
		delete pShellManager;
	}

	// Since the dialog has been closed, return FALSE so that we exit the
	//  application, rather than start the application's message pump.

	return FALSE;
}	// end InitInstance


BEGIN_MESSAGE_MAP(CFPTMApp, CWinApp)
	ON_COMMAND(ID_RUNTIMEOPTIONS_NEWEVENTLIST, &CFPTMApp::OnRuntimeoptionsNewEventList)
	ON_COMMAND(ID_RUNTIMEOPTIONS_DELETEEVENTLIST, &CFPTMApp::OnRuntimeoptionsDeleteEventList)
END_MESSAGE_MAP()


// MAG 241108
// Called from menu item, adds new empty event list
void 
CFPTMApp::OnRuntimeoptionsNewEventList()
{
	// TODO: Add your command handler code here
	myFPTM.OnRuntimeoptionsNewEventList();

	return;
}


void
CFPTMApp::OnRuntimeoptionsDeleteEventList()
{
	// TODO: Add your command handler code here
	myFPTM.OnRuntimeoptionsDeleteEventList();

	return;
}


// MAG 250904 Get Date Time String
// Add to simplify getting date strings
// NOTE can call with no parameter to get current time.
CString
CFPTMApp::GetDTS(CTime ctin)
{
	CString cs;
	CTime tnow;

	if (ctin == NULL) {
		tnow = CTime::GetCurrentTime();
	} else {
		tnow = ctin;
	}
	cs.Format(L"%02d/%02d/%02d %02d:%02d:%02d ", tnow.GetMonth(), tnow.GetDay(), tnow.GetYear() - 2000, tnow.GetHour(), tnow.GetMinute(), tnow.GetSecond());

	return cs;
}


// MAG Character version of DTS
int
CFPTMApp::GetDTSC(char *dtss, CTime ctin, int useComma)  // useComma defaults to 0
{
	CString cs;
	CTime tnow;
	char usec[3] = {}; // comma, space, endl OR space, endl

	if (dtss == NULL) return 0;

	if (useComma == 0) {
		usec[0] = ' ';
		usec[1] = 0;
	} else {
		usec[0] = ',';
		usec[1] = ' ';
	}
	// note usec[2] == 0

	if (ctin == NULL) {
		tnow = CTime::GetCurrentTime();
	} else {
		tnow = ctin;
	}
	
	try {
		sprintf_s(dtss,40,"%02d/%02d/%02d%s %02d:%02d:%02d%s", tnow.GetMonth(), tnow.GetDay(), tnow.GetYear() - 2000, usec, tnow.GetHour(), tnow.GetMinute(), tnow.GetSecond(),usec);
	}
	catch (const std::exception& e) {
		CString err;
		err.Format(L"ERROR in GetDTSC: %S", e.what());
		this->m_BACdlg->m_status.AddString(err);
		return 0;
	}
	catch (...) {
		CString err;
		err.Format(L"ERROR in GetDTSC: Unknown");
		this->m_BACdlg->m_status.AddString(err);
		return 0;
	}

	return 1;
}
