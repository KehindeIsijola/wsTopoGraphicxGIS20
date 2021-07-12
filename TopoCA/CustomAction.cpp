
#include "stdafx.h"

extern "C" BOOL CodeValidate(CString code)
{
	
	CString s, AccessCode = code; AccessCode.Trim();
	char *str = (char*)s.GetBuffer();
	int n = 0;
	char t;

	{// first 4 chars, sum to be divisible by 5
		s = AccessCode.Left(4);	//n=atoi(str);	
		for (int i = 0; i < s.GetLength(); i++)
		{
			t = s[i];
			n += int(t);
		}
		if(n%5 != 0)
		return false;
	  }
		{// second 4 chars, sum to be divisible by 2
		n=0;
			s = AccessCode.Mid(4,4);//	n=atoi(str);
		for (int i = 0; i < s.GetLength(); i++)
		{
			t = s[i];
			n += int(t);
		}
		if(n%2 != 0)
			return false;
	  }

	{// third 4 chars, sum to be divisible by 7
		n=0;
		s = AccessCode.Mid(8,4);//	n=atoi(str);
		for (int i = 0; i < s.GetLength(); i++)
		{
			t = s[i];
			n += int(t);
		}
				if(n%7 != 0)
			return false;
  }
	{// last 4 chars, sum to be divisible by 4
	n=0;
		s = AccessCode.Right(4);//	n=atoi(str);
		for (int i = 0; i < s.GetLength(); i++)
		{
			t = s[i];
			n += int(t);
		}
		if(n%4 != 0 )
			return false;
	  }
	s.ReleaseBuffer();
	return true;
}
UINT __stdcall CheckPID(MSIHANDLE hInstall)
{
	HRESULT hr = S_OK;
	UINT er = ERROR_SUCCESS;
	DWORD PidLen = MAX_PATH;
	CString Pid = _T("");
//	BOOL Piu;

	hr = WcaInitialize(hInstall, "CheckPID");
	ExitOnFailure(hr, "Failed to initialize");

	WcaLog(LOGMSG_STANDARD, "Initialized.");

	// TODO: Add your custom action code here.

	MsiGetProperty (hInstall, (LPCWSTR)"PIDKEY", Pid.GetBuffer(), &PidLen);
	MsiSetProperty (hInstall, (LPCWSTR)"PIDACCEPTED", (LPCWSTR)(CodeValidate(Pid) ? "1" : "0" ));
	return ERROR_SUCCESS;

LExit:
	er = SUCCEEDED(hr) ? ERROR_SUCCESS : ERROR_INSTALL_FAILURE;
	return WcaFinalize(er);
}


// DllMain - Initialize and cleanup WiX custom action utils.
extern "C" BOOL WINAPI DllMain(
	__in HINSTANCE hInst,
	__in ULONG ulReason,
	__in LPVOID
	)
{
	switch(ulReason)
	{
	case DLL_PROCESS_ATTACH:
		WcaGlobalInitialize(hInst);
		break;

	case DLL_PROCESS_DETACH:
		WcaGlobalFinalize();
		break;
	}

	return TRUE;
}

