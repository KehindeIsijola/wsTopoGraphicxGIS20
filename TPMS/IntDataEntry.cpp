// IndDataEntry.cpp : implementation file
//

#include "stdafx.h"
#include "TPMS.h"
#include "IntDataEntry.h"
#include "afxdialogex.h"


// CIndDataEntry dialog

IMPLEMENT_DYNAMIC(CIntDataEntry, CDialog)

CIntDataEntry::CIntDataEntry(CWnd* pParent /*=NULL*/)
	: CDialog(CIntDataEntry::IDD, pParent)
	, m_intData(0)
{

}

CIntDataEntry::~CIntDataEntry()
{
}

void CIntDataEntry::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT1, intDataCtrl);
	DDX_Control(pDX, IDC_STATIC_INT, m_DataHeader);
}


BEGIN_MESSAGE_MAP(CIntDataEntry, CDialog)
END_MESSAGE_MAP()


// CIntDataEntry message handlers
