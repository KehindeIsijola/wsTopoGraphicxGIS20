// BingAPIKey.cpp : implementation file
//

#include "stdafx.h"
#include "TopoGraphicxGIS.h"
#include "BingAPIKey.h"
#include "afxdialogex.h"


// CBingAPIKey dialog

IMPLEMENT_DYNAMIC(CBingAPIKey, CDialogEx)

CBingAPIKey::CBingAPIKey(CWnd* pParent /*=NULL*/)
	: CDialogEx(CBingAPIKey::IDD, pParent)
    , m_strBingAdd(_T("https://www.microsoft.com/en-us/maps/create-a-bing-maps-key"))
	, m_strBingKey(_T(""))
{

}

CBingAPIKey::~CBingAPIKey()
{
}

void CBingAPIKey::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT_BINGAPI, m_editBingAPI);
	DDX_Text(pDX, IDC_EDIT_BINGAPI, m_strBingKey);
}


BEGIN_MESSAGE_MAP(CBingAPIKey, CDialogEx)
    ON_EN_CHANGE(IDC_EDIT_BINGAPI, &CBingAPIKey::OnEnChangeEditBingapi)
	ON_BN_CLICKED(IDC_BTN_LINK, &CBingAPIKey::OnBnClickedBtnLink)
END_MESSAGE_MAP()


// CBingAPIKey message handlers

/*
void CBingAPIKey::OnBnClickedBtnBingadd()
    {
    // TODO: Add your control notification handler code here
	HINSTANCE result = ShellExecute(NULL, _T("open"), m_strBingAdd, NULL, NULL, SW_SHOWNORMAL);
    }
*/

void CBingAPIKey::OnEnChangeEditBingapi()
    {
         UpdateData();
    // TODO:  If this is a RICHEDIT control, the control will not
    // send this notification unless you override the CDialogEx::OnInitDialog()
    // function and call CRichEditCtrl().SetEventMask()
    // with the ENM_CHANGE flag ORed into the mask.

    // TODO:  Add your control notification handler code here
    }


BOOL CBingAPIKey::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  Add extra initialization here

	return TRUE;  // return TRUE unless you set the focus to a control
				  // EXCEPTION: OCX Property Pages should return FALSE
}


void CBingAPIKey::OnBnClickedBtnLink()
{
	theApp.m_myCmdLine = m_strBingAdd;
	theApp.m_pHomeieTemplate->OpenDocumentFile(NULL, TRUE, TRUE);

	// TODO: Add your control notification handler code here
}
