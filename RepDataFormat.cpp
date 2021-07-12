// RepDataFormat.cpp : implementation file
//

#include "stdafx.h"
#include "TopoGraphicxGIS.h"
#include "RepDataFormat.h"
#include "afxdialogex.h"


// CRepDataFormat dialog

IMPLEMENT_DYNAMIC(CRepDataFormat, CDialogEx)

CRepDataFormat::CRepDataFormat(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DLG_REPFORMAT, pParent)
{

	m_nFormat = 1;
}

CRepDataFormat::~CRepDataFormat()
{
}

void CRepDataFormat::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CHK_APPEND, m_chkAppenr);
	DDX_Control(pDX, IDC_RADIO_COMMA, m_RadComma);
	DDX_Control(pDX, IDC_RADIO_SPACE, m_RadSpace);
	DDX_Control(pDX, IDC_RADIO_TAB, m_RadTab);
	DDX_Control(pDX, IDC_RADIO_NONE, m_RadNone);
}


BEGIN_MESSAGE_MAP(CRepDataFormat, CDialogEx)
	ON_BN_CLICKED(IDC_RADIO_COMMA, &CRepDataFormat::OnBnClickedRadioComma)
	ON_BN_CLICKED(IDC_RADIO_SPACE, &CRepDataFormat::OnBnClickedRadioSpace)
	ON_BN_CLICKED(IDC_RADIO_TAB, &CRepDataFormat::OnBnClickedRadioTab)
	ON_BN_CLICKED(IDC_RADIO_NONE, &CRepDataFormat::OnBnClickedRadioNone)
END_MESSAGE_MAP()


// CRepDataFormat message handlers


BOOL CRepDataFormat::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  Add extra initialization here
	m_RadComma.SetCheck(BST_CHECKED);
	m_RadTab.SetCheck(BST_UNCHECKED);
	m_RadSpace.SetCheck(BST_UNCHECKED);
	m_RadNone.SetCheck(BST_UNCHECKED);
	m_nFormat = 1;
	return TRUE;  // return TRUE unless you set the focus to a control
				  // EXCEPTION: OCX Property Pages should return FALSE
}


void CRepDataFormat::OnBnClickedRadioComma()
{
	m_nFormat = 1;
}


void CRepDataFormat::OnBnClickedRadioSpace()
{
	m_nFormat = 2;
}


void CRepDataFormat::OnBnClickedRadioTab()
{
	m_nFormat = 3;
}


void CRepDataFormat::OnBnClickedRadioNone()
{
	m_nFormat = 0;
	// TODO: Add your control notification handler code here
}
