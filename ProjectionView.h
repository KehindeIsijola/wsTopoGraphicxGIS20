#pragma once
#include "ViewTree.h"

class CProjectionView :	public CViewTree
{
	// Construction
public:
	CProjectionView();
public:
	virtual ~CProjectionView();

	// Implementation
	void Initialize(CString files);
	int gcsCount, pcsCount;
	void RefreshList(int gcsCount, int pcsCount);
	void UpdateStatusBar(int gcsCount, int pcsCount);

protected:
	DECLARE_MESSAGE_MAP()

};

