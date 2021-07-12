// HFString.cpp : implementation file
//

#include "stdafx.h"
#include "Resource.h"
#include "TPMS.h"
#include "HFString.h"
#include "..\TpSymbols.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CHFString dialog


CHFString::CHFString(CWnd* pParent /*=NULL*/)
	: CDialog(CHFString::IDD, pParent)
{
	m_bHeader = TRUE;
	//{{AFX_DATA_INIT(CHFString)
	m_strPreview = _T("");
	m_staPreview = _T("");
	m_EditHF = 1;
	m_EditLi = 1;
	//}}AFX_DATA_INIT
}
CHFString::~CHFString()
{
}


void CHFString::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CHFString)
	DDX_Control(pDX, IDC_EDIT_LI, m_EditLiCtrl);
	DDX_Control(pDX, IDC_STATIC_HF, m_StaHFCtrl);
	DDX_Control(pDX, IDC_STATIC_SL, m_StaSListCtrl);
	DDX_Control(pDX, IDC_EDIT_HF, m_EditHFCtrl);
	DDX_Control(pDX, IDC_BUTTON_HF, m_HFBtnCtrl);
	DDX_Control(pDX, IDC_STATIC_PREVIEW, m_staPreviewCtrl);
	DDX_Control(pDX, IDC_EDIT_PREVIEW, m_strPreviewCtrl);
	DDX_Text(pDX, IDC_EDIT_PREVIEW, m_strPreview);
	DDX_Text(pDX, IDC_STATIC_PREVIEW, m_staPreview);
	DDX_Text(pDX, IDC_EDIT_HF, m_EditHF);
	DDV_MinMaxInt(pDX, m_EditHF, 0, 99);
	DDX_Text(pDX, IDC_EDIT_LI, m_EditLi);
	DDV_MinMaxInt(pDX, m_EditLi, 0, 73);
	//}}AFX_DATA_MAP
	DDX_Control(pDX, IDC_LIST_HF2, m_HListCtrl);
	DDX_Control(pDX, IDC_LIST_HF, m_FListCtrl);
}


BEGIN_MESSAGE_MAP(CHFString, CDialog)
	//{{AFX_MSG_MAP(CHFString)
	ON_EN_CHANGE(IDC_EDIT_PREVIEW, OnChangeEditPreview)
	ON_BN_CLICKED(IDC_BUTTON_HF, OnButtonHf)
	ON_EN_CHANGE(IDC_EDIT_HF, OnChangeEditHf)
	ON_EN_CHANGE(IDC_EDIT_LI, OnChangeEditLi)
	ON_BN_CLICKED(IDC_BUTTON_DEL, OnButtonDel)
	ON_BN_CLICKED(IDC_BUTTON_DELALL, OnButtonDelall)
	ON_BN_CLICKED(IDC_BUTTON_HELP, OnButtonHelp)
	//}}AFX_MSG_MAP
	ON_NOTIFY(LVN_KEYDOWN, IDC_LIST_HF2, &CHFString::OnLvnKeydownListHf2)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LIST_HF, &CHFString::OnLvnKeydownListHf)
	ON_NOTIFY(NM_HOVER, IDC_LIST_HF2, &CHFString::OnNMHoverListHf2)
	ON_NOTIFY(NM_HOVER, IDC_LIST_HF, &CHFString::OnNMHoverListHf)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CHFString message handlers

void CHFString::OnChangeEditPreview() 
{
		
	if(m_EditLi + HEADERITEMS > m_strHFItems.GetSize())
		return;
	m_strPreview = m_strHFItems[m_EditLi + HEADERITEMS - 1];
	UpdateData(FALSE);

	if(m_strPreview.GetLength() < 3)
	{
		if(AfxMessageBox(IDS_HEADER_DEL + (m_strPreview.Left(1) == "F" ), MB_OKCANCEL) == IDOK)
			m_strHFItems.RemoveAt(m_EditLi + HEADERITEMS - 1);
	}

	// TODO: Add your control notification handler code here
	
}

void CHFString::OnButtonHf() 
{
	int is = m_strHFItems.GetSize();
	CString  s, pn, dn,  edit2str, str = _T(""), sa = _T("All Pages");
	
	if(m_hf.DoModal() == IDOK)
	{

		edit2str.Format(_T("%02d"),m_EditHF);
		if(m_bHeader)
			str = _T("H") + edit2str.Left(2);
		else
			str = _T("F") + edit2str.Left(2);
	
		pn.LoadString(IDS_PAGENO);
		dn.LoadString(IDS_DOCNAME);
		s.LoadString(m_hf.m_nHFItem + IDS_SURVEY_ORDER);
		if(s == pn || s == dn)
			str += s;
		else
			str+= s + m_strHFItems[m_hf.m_nHFItem];/* + HEADERITEMS];*/
		
		m_strHFItems.Add(str);
		m_EditLi = m_strHFItems.GetSize() - HEADERITEMS;
		m_strPreview = str;

		if(m_bHeader)
		{
			m_HListCtrl.SetItemText(m_EditLi, 1, str);
			m_HListCtrl.SetItemText(m_EditLi, 2, sa);
		}
		else
		{
			m_FListCtrl.SetItemText(m_EditLi, 1, edit2str);
			m_FListCtrl.SetItemText(m_EditLi, 2, sa);
		}

	UpdateData(FALSE);
	}
	
}

void CHFString::OnChangeEditHf() 
{
	UpdateData();	
	// TODO: Add your control notification handler code here
	
}

BOOL CHFString::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	CString str, edit2str;
	BOOL Q = FALSE;
	edit2str.Format(_T("%02d"),m_EditHF);
	str.LoadString(IDS_DELETE_ALL);
	((CButton*)GetDlgItem(IDC_BUTTON_DELALL))->SetWindowText(str);
	str.LoadString(IDS_VIEW_LISTITEM);
	((CButton*)GetDlgItem(IDC_STATIC_SL))->SetWindowText(str);
	str.LoadString(IDS_PREVIEW);
	m_staPreviewCtrl.SetWindowText(str);
	if(m_bHeader)
	{
		str.LoadString(IDS_HEADER_LINENO);
		((CButton*)GetDlgItem(IDC_STATIC_HF))->SetWindowText(str);
		str.LoadString(IDS_SET_HEADER);
		((CButton*)GetDlgItem(IDC_BUTTON_HF))->SetWindowText(str);
		str = _T("Set Header String");
		SetWindowText(str);
		/*
		if(m_strHFItems.GetSize() == HEADERITEMS)
			m_strPreview = "H"+edit2str;
		else
			for(int i = HEADERITEMS; i < m_strHFItems.GetSize(), !Q; i++)
			{
				if(Q = m_strHFItems[i].GetAt(0) == 'H')
				{
					m_strPreview = m_strHFItems[i];
					break;
				}
			}*/
	}
	else 
	{
		str.LoadString(IDS_FOOTER_LINENO);
		((CButton*)GetDlgItem(IDC_STATIC_HF))->SetWindowText(str);
		str.LoadString(IDS_SET_FOOTER);
		((CButton*)GetDlgItem(IDC_BUTTON_HF))->SetWindowText(str);
		str = _T("Set Footer String");
		SetWindowText(str);
		/*
		if(m_strHFItems.GetSize() == HEADERITEMS)
			m_strPreview = "F"+edit2str;
		else
			for(int i = HEADERITEMS; i < m_strHFItems.GetSize(), !Q; i++)
			{
				if(Q = m_strHFItems[i].GetAt(0) == 'F')
				{
					m_strPreview = m_strHFItems[i];
					break;
				}
			}*/
	}
	UpdateData(FALSE);
	// TODO: Add extra initialization here
    m_HListCtrl.SetExtendedStyle(m_HListCtrl.GetExtendedStyle()| LVS_EX_CHECKBOXES | LVS_EX_GRIDLINES);
    m_FListCtrl.SetExtendedStyle(m_FListCtrl.GetExtendedStyle()| LVS_EX_CHECKBOXES | LVS_EX_GRIDLINES);
	CStringArray sa;
	sa.Add(_T("Header String"));
	sa.Add(_T("Header Line No"));
	sa.Add(_T("Item Appearing"));
	SetColumns(&m_HListCtrl, sa);
	sa.SetSize(0);
	sa.Add(_T("Footer String"));
	sa.Add(_T("Footer Line No"));
	sa.Add(_T("Item Appearing"));
	SetColumns(&m_FListCtrl, sa);

	if(m_strHFItems.GetSize() > HEADERITEMS)
		for(int i = HEADERITEMS; i < m_strHFItems.GetSize(); i++)
		{
			str = m_strHFItems[i];
			sa.SetSize(0);
			sa.Add(str);
			sa.Add(_T(""));
			sa.Add(_T(""));
			if(str.GetAt(0) == 'H')
				InsertOneItem(&m_HListCtrl, sa);
			else
				InsertOneItem(&m_FListCtrl, sa);
		}

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CHFString::SetHFItems(CStringArray& strHFItems)
{
//	m_strHFItems.SetSize(strHFItems.GetSize());
//	for(int i = 0; i < strHFItems.GetSize(); i++)
//		m_strHFItems[i] = strHFItems[i];
		m_strHFItems.Copy(strHFItems);

}

void CHFString::OnChangeEditLi() 
{
	UpdateData();	
	if(m_strHFItems.GetSize() > m_EditLi + HEADERITEMS )
	{
		m_strPreview = m_strHFItems[m_EditLi + HEADERITEMS - 1];
		UpdateData(FALSE);
	}
	else
	{
		CString s;
		int i = m_strHFItems.GetSize() - 1;
		s.Format(IDS_SLIST_WARNING, m_strHFItems[i]);
		if(AfxMessageBox(s, MB_YESNOCANCEL) == IDYES)
			m_strHFItems.Add(m_strPreview);
	}
	// TODO: Add your control notification handler code here
}

void CHFString::OnButtonDel() 
{
	// TODO: Add your control notification handler code here
	CString str;
	BOOL Q;
		
	if(m_bHeader)
		str.LoadString(IDS_REMOVE_H);
	else
		str.LoadString(IDS_REMOVE_F);

	if(AfxMessageBox(str, MB_YESNOCANCEL) == IDYES)
		{
			if(m_strHFItems.GetSize() > HEADERITEMS)
			{
				Q = m_strHFItems[HEADERITEMS + m_EditLi - 1].GetAt(0) == 'H';
				m_strHFItems.RemoveAt(HEADERITEMS + m_EditLi - 1);
				if(m_EditLi > 1)
					m_EditLi --;
				if(Q)
					m_HListCtrl.DeleteItem(m_EditLi-1);
				else
					m_FListCtrl.DeleteItem(m_EditLi-1);
				UpdateData(FALSE);
			}
		}
}

void CHFString::OnButtonDelall() 
{
	CString s;
	s.LoadString(IDS_REMOVE_ALL);
	if(AfxMessageBox(s, MB_YESNOCANCEL) == IDYES)
		if(m_strHFItems.GetSize() > HEADERITEMS)
		{
			for (int i = 0; i < m_EditLi; i++)
			{
				BOOL Q = m_strHFItems[HEADERITEMS + i].GetAt(0) == 'H';
				m_strHFItems.RemoveAt(HEADERITEMS + i);

				if(Q)
					m_HListCtrl.DeleteItem(i);
				else
					m_FListCtrl.DeleteItem(i);
			}
			m_EditLi = 1;
			UpdateData(FALSE);
		}
	
}

void CHFString::OnButtonHelp() 
{
	CString s = AfxGetApp()->m_pszHelpFilePath;
	s += "::/afx_headerfooter_dialog.htm";
	::HtmlHelp(NULL, s,	HH_DISPLAY_TOPIC, 0);
	
}

void CHFString::OnLvnKeydownListHf2(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	UINT key = pLVKeyDow->wVKey;
	int nItem;
	LVITEM lvitem;
	nItem = m_FListCtrl.GetItem(&lvitem);
     if(m_FListCtrl.GetItemState(lvitem.iItem, LVIS_SELECTED) == LVIS_SELECTED)
	 {
		if(isalpha(key))
		{
			m_keyEntry.AppendChar(key);
		AfxMessageBox(m_keyEntry);
			m_FListCtrl.SetItemText(lvitem.iItem, lvitem.iSubItem, m_keyEntry);
		}
	// TODO: Add your control notification handler code here
	 }
	*pResult = 0;
}

void CHFString::OnLvnKeydownListHf(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	UINT key = pLVKeyDow->wVKey;
	LVITEM lvitem;

	int nItem = m_HListCtrl.GetItem(&lvitem);
     if(m_HListCtrl.GetItemState(lvitem.iItem, LVIS_SELECTED) == LVIS_SELECTED)
	 {
     //LVIS_SELECTED
		if(isalpha(key))
		{
			m_keyEntry.AppendChar(key);
				AfxMessageBox(m_keyEntry);
			m_HListCtrl.SetItemText(lvitem.iItem, lvitem.iSubItem, m_keyEntry);
		}
	 }
		*pResult = 0;
	// TODO: Add your control notification handler code here
}

void CHFString::OnNMHoverListHf2(NMHDR *pNMHDR, LRESULT *pResult)
{
	m_keyEntry.Empty();
	// TODO: Add your control notification handler code here
	*pResult = 0;
}

void CHFString::OnNMHoverListHf(NMHDR *pNMHDR, LRESULT *pResult)
{
	m_keyEntry.Empty();
	// TODO: Add your control notification handler code here
	*pResult = 0;
}
