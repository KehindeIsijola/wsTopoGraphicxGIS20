#pragma once
#include "afx.h"


#ifdef TPMS_IMPL
#define CLASS_DECL_TPMS   __declspec(dllexport)
#else
#define CLASS_DECL_TPMS   __declspec(dllimport)
#endif

/////////////////////////////////////////////////////////////////////////////
// CAnnotate dialog

class CLASS_DECL_TPMS CCSVFile : public CStdioFile
{

public:

  enum Mode { modeRead, modeWrite };
  CCSVFile(LPCTSTR lpszFilename, Mode mode = modeRead);
  ~CCSVFile(void);

  LONGLONG  ReadDataWb(CStringArray &arr, LONGLONG nBytes=0);
  bool ReadData(CStringArray &arr);
  void WriteData(CStringArray &arr);

#ifdef _DEBUG

  Mode m_nMode;

#endif


};