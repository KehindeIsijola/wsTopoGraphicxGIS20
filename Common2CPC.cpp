// Common2CPC.cpp : implementation file
//

#include "stdafx.h"
#include "TopoGraphicxGIS.h"
#include "Common2CPC.h"
#include "afxdialogex.h"
//#include "Resource.h"


// CCommon2CPC dialog

IMPLEMENT_DYNAMIC(CCommon2CPC, CDialogEx)

CCommon2CPC::CCommon2CPC(CWnd* pParent /*=NULL*/)
	: CDialogEx(CCommon2CPC::IDD, pParent)
    , m_Point1(_T(""))
    , m_Point2(_T(""))
    , m_PT1ON(_T(""))
    , m_PT1OE(_T(""))
    , m_PT1NN(_T(""))
    , m_PT1NE(_T(""))
    , m_PT2ON(_T(""))
    , m_PT2OE(_T(""))
    , m_PT2NN(_T(""))
    , m_PT2NE(_T(""))
{

}

CCommon2CPC::~CCommon2CPC()
{
}

void CCommon2CPC::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_EDIT_PT1, m_Point1Ctrl);
    DDX_Control(pDX, IDC_EDIT_PT2, m_Point2Ctrl);
    DDX_Control(pDX, IDC_EDIT_PT1_ON, m_PT1ONCtrl);
    DDX_Control(pDX, IDC_EDIT_PT1_OE, m_PT1OECtrl);
    DDX_Control(pDX, IDC_EDIT_PT1_NN, m_PT1NNCtrl);
    DDX_Control(pDX, IDC_EDIT_PT1_NE, m_PT1NECtrl);
    DDX_Control(pDX, IDC_EDIT_PT2_ON, m_PT2ONCtrl);
    DDX_Control(pDX, IDC_EDIT_PT2_OE, m_PT2OECtrl);
    DDX_Control(pDX, IDC_EDIT_PT2_NN, m_PT2NNCtrl);
    DDX_Control(pDX, IDC_EDIT_PT2_NE, m_PT2NECtrl);
    DDX_Text(pDX, IDC_EDIT_PT1, m_Point1);
    DDX_Text(pDX, IDC_EDIT_PT2, m_Point2);
    DDX_Text(pDX, IDC_EDIT_PT1_ON, m_PT1ON);
    DDX_Text(pDX, IDC_EDIT_PT1_OE, m_PT1OE);
    DDX_Text(pDX, IDC_EDIT_PT1_NN, m_PT1NN);
    DDX_Text(pDX, IDC_EDIT_PT1_NE, m_PT1NE);
    DDX_Text(pDX, IDC_EDIT_PT2_ON, m_PT2ON);
    DDX_Text(pDX, IDC_EDIT_PT2_OE, m_PT2OE);
    DDX_Text(pDX, IDC_EDIT_PT2_NN, m_PT2NN);
    DDX_Text(pDX, IDC_EDIT_PT2_NE, m_PT2NE);
    }


BEGIN_MESSAGE_MAP(CCommon2CPC, CDialogEx)
    ON_EN_CHANGE(IDC_EDIT_PT1, &CCommon2CPC::OnEnChangeEditPt1)
    ON_EN_CHANGE(IDC_EDIT_PT1_ON, &CCommon2CPC::OnEnChangeEditPt1On)
    ON_EN_CHANGE(IDC_EDIT_PT1_OE, &CCommon2CPC::OnEnChangeEditPt1Oe)
    ON_EN_CHANGE(IDC_EDIT_PT1_NN, &CCommon2CPC::OnEnChangeEditPt1Nn)
    ON_EN_CHANGE(IDC_EDIT_PT1_NE, &CCommon2CPC::OnEnChangeEditPt1Ne)
    ON_EN_CHANGE(IDC_EDIT_PT2, &CCommon2CPC::OnEnChangeEditPt2)
    ON_EN_CHANGE(IDC_EDIT_PT2_ON, &CCommon2CPC::OnEnChangeEditPt2On)
    ON_EN_CHANGE(IDC_EDIT_PT2_OE, &CCommon2CPC::OnEnChangeEditPt2Oe)
    ON_EN_CHANGE(IDC_EDIT_PT2_NN, &CCommon2CPC::OnEnChangeEditPt2Nn)
    ON_EN_CHANGE(IDC_EDIT_PT2_NE, &CCommon2CPC::OnEnChangeEditPt2Ne)
END_MESSAGE_MAP()


// CCommon2CPC message handlers


void CCommon2CPC::OnEnChangeEditPt1()
    {
    // TODO:  If this is a RICHEDIT control, the control will not
    // send this notification unless you override the CDialogEx::OnInitDialog()
    // function and call CRichEditCtrl().SetEventMask()
    // with the ENM_CHANGE flag ORed into the mask.

    // TODO:  Add your control notification handler code here
    }


void CCommon2CPC::OnEnChangeEditPt1On()
    {
    // TODO:  If this is a RICHEDIT control, the control will not
    // send this notification unless you override the CDialogEx::OnInitDialog()
    // function and call CRichEditCtrl().SetEventMask()
    // with the ENM_CHANGE flag ORed into the mask.

    // TODO:  Add your control notification handler code here
    }


void CCommon2CPC::OnEnChangeEditPt1Oe()
    {
    // TODO:  If this is a RICHEDIT control, the control will not
    // send this notification unless you override the CDialogEx::OnInitDialog()
    // function and call CRichEditCtrl().SetEventMask()
    // with the ENM_CHANGE flag ORed into the mask.

    // TODO:  Add your control notification handler code here
    }


void CCommon2CPC::OnEnChangeEditPt1Nn()
    {
    // TODO:  If this is a RICHEDIT control, the control will not
    // send this notification unless you override the CDialogEx::OnInitDialog()
    // function and call CRichEditCtrl().SetEventMask()
    // with the ENM_CHANGE flag ORed into the mask.

    // TODO:  Add your control notification handler code here
    }


void CCommon2CPC::OnEnChangeEditPt1Ne()
    {
    // TODO:  If this is a RICHEDIT control, the control will not
    // send this notification unless you override the CDialogEx::OnInitDialog()
    // function and call CRichEditCtrl().SetEventMask()
    // with the ENM_CHANGE flag ORed into the mask.

    // TODO:  Add your control notification handler code here
    }


void CCommon2CPC::OnEnChangeEditPt2()
    {
    // TODO:  If this is a RICHEDIT control, the control will not
    // send this notification unless you override the CDialogEx::OnInitDialog()
    // function and call CRichEditCtrl().SetEventMask()
    // with the ENM_CHANGE flag ORed into the mask.

    // TODO:  Add your control notification handler code here
    }


void CCommon2CPC::OnEnChangeEditPt2On()
    {
    // TODO:  If this is a RICHEDIT control, the control will not
    // send this notification unless you override the CDialogEx::OnInitDialog()
    // function and call CRichEditCtrl().SetEventMask()
    // with the ENM_CHANGE flag ORed into the mask.

    // TODO:  Add your control notification handler code here
    }


void CCommon2CPC::OnEnChangeEditPt2Oe()
    {
    // TODO:  If this is a RICHEDIT control, the control will not
    // send this notification unless you override the CDialogEx::OnInitDialog()
    // function and call CRichEditCtrl().SetEventMask()
    // with the ENM_CHANGE flag ORed into the mask.

    // TODO:  Add your control notification handler code here
    }


void CCommon2CPC::OnEnChangeEditPt2Nn()
    {
    // TODO:  If this is a RICHEDIT control, the control will not
    // send this notification unless you override the CDialogEx::OnInitDialog()
    // function and call CRichEditCtrl().SetEventMask()
    // with the ENM_CHANGE flag ORed into the mask.

    // TODO:  Add your control notification handler code here
    }


void CCommon2CPC::OnEnChangeEditPt2Ne()
    {
    // TODO:  If this is a RICHEDIT control, the control will not
    // send this notification unless you override the CDialogEx::OnInitDialog()
    // function and call CRichEditCtrl().SetEventMask()
    // with the ENM_CHANGE flag ORed into the mask.

    // TODO:  Add your control notification handler code here
    }
