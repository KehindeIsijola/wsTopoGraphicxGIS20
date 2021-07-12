// filenewd.cpp : implementation file
//

#include "stdafx.h"
#include "resource.h"
#include "TopoGraphicxGIS.h"
#include "filenewd.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFileNewDialog dialog
CFileNewDialog::CFileNewDialog(CWnd* pParent)
		: CDialog(CFileNewDialog::IDD, pParent)
	{

	}

CFileNewDialog::~CFileNewDialog()
		{
		}

void CFileNewDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFileNewDialog)
	DDX_Control(pDX, IDC_LIST_DOCTYPE, m_listbox);
	DDX_LBIndex(pDX, IDC_LIST_DOCTYPE, m_nSel);
	//}}AFX_DATA_MAP
}

/////////////////////////////////////////////////////////////////////////////
// CFileNewDialog message handlers


void CFileNewDialog::OnDblclkDatedialogList()
{
	OnOK();
}

BEGIN_MESSAGE_MAP(CFileNewDialog, CDialog)
	//{{AFX_MSG_MAP(CFileNewDialog)
	ON_LBN_DBLCLK(IDC_LIST_DOCTYPE, OnDblclkDatedialogList)
	//}}AFX_MSG_MAP
//	ON_NOTIFY(LVN_HOTTRACK, IDC_LIST_DOCTYPE, OnLvnHotTrackListDoctype)
	ON_NOTIFY(LVN_COLUMNCLICK, IDC_LIST_DOCTYPE, OnLvnColumnclickListDoctype)
	ON_NOTIFY(LVN_ITEMACTIVATE, IDC_LIST_DOCTYPE, OnLvnItemActivateListDoctype)
	ON_NOTIFY(NM_DBLCLK, IDC_LIST_DOCTYPE, OnNMDblclkListDoctype)
	ON_NOTIFY(NM_CLICK, IDC_LIST_DOCTYPE, OnNMClickListDoctype)
END_MESSAGE_MAP()

BOOL CFileNewDialog::OnInitDialog()
{

	CTopoGraphicxGISApp* pApp = (CTopoGraphicxGISApp*)AfxGetApp(); 
	CDialog::OnInitDialog();
		m_listbox.SetExtendedStyle(LVS_EX_TRACKSELECT |LVS_EX_CHECKBOXES|
			LVS_EX_ONECLICKACTIVATE | LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
	int r = 200;
	CImageList imglst;
	imglst.Create(32, 32, FALSE,  0, 1);
	for(int i = 0; i < pApp->m_Doc_IconIDs.GetSize(); i++)
	{
		imglst.Add(pApp->LoadIcon((UINT)pApp->m_Doc_IconIDs[i]));
	}
	m_pSelectedTemplate = NULL;

	CString str;
	int ret = str.LoadString(IDS_NEWFILE_DLG);
	CDialog::SetWindowText(str);

	LVITEM lvitem;
	// fill in image lists
	m_listbox.SetImageList(&imglst, LVSIL_SMALL);


	for(int i = 0; i < 2; i++)
	{
	ret = str.LoadString(IDS_NEWDOC_NAME + i);
	m_listbox.InsertColumn(i, str, LVCFMT_LEFT, (i + 1)*r,1);
	}

	int iItem = 0, iSubItem;
	POSITION pos = AfxGetApp()->GetFirstDocTemplatePosition();
	CMultiDocTemplate* pDocTemplate;
//	int nDocCount = AfxGetApp()->m_pDocManager->GetDocumentCount();
	CString s/*, s0, s1*/;
	// add all the CMultiDocTemplates in the list by name
	while (pos != NULL)
	{
		lvitem.iItem = iItem;
		lvitem.iImage = iItem;
		pDocTemplate = (CMultiDocTemplate*)AfxGetApp()->GetNextDocTemplate(pos);
		ASSERT_KINDOF(CMultiDocTemplate, pDocTemplate);
		if (pDocTemplate->GetDocString(s, CMultiDocTemplate::filterName))// && !s.IsEmpty())
		{
	//	pDocTemplate->GetDocString(s0,CMultiDocTemplate::filterName);
	//	pDocTemplate->GetDocString(s1,CMultiDocTemplate::filterExt);
			// add it to the listbox
			int ret;
			for (iSubItem = 0; iSubItem < 2; iSubItem++)
			{

				lvitem.mask = LVIF_TEXT | (iSubItem == 0? LVIF_IMAGE : 0);
				lvitem.iSubItem = iSubItem;

				//	s.LoadString(IDS_TOPOGRAPHICS_DTL + iItem);
				if(iSubItem == 1)
					ret = s.LoadString((UINT)pApp->m_Doc_DetailsIDs.GetAt(iItem));
				lvitem.pszText = s.GetBuffer();

				if (iSubItem == 0)
					m_listbox.InsertItem(&lvitem); // insert new item
				else
					m_listbox.SetItem(&lvitem); // modify existing item (the sub-item text)
			}
		m_listbox.SetItemData(iItem, (DWORD_PTR)pDocTemplate);
		}
	//	m_listbox.Update(iItem);
	iItem++;
	}

	int nTemplates = m_listbox.GetItemCount();
	if (nTemplates == 0)
	{
		TRACE(traceAppMsg, 0, "Error: no document templates to select from!\n");
		EndDialog(-1); // abort
	}
	else if (nTemplates == 1)
	{
		// get the first/only item
		m_pSelectedTemplate = (CMultiDocTemplate*)m_listbox.GetItemData(0);
		ASSERT_VALID(m_pSelectedTemplate);
		ASSERT_KINDOF(CMultiDocTemplate, m_pSelectedTemplate);
		EndDialog(IDOK);    // done
	}
	else
	{
		// set selection to the first one (NOT SORTED)
		m_listbox.SetHotItem(0);
	}

	return 0;
}

void CFileNewDialog::OnOK()
{
	// if listbox has selection, set the selected template
	int nIndex = m_nSel;
	if (nIndex == -1)
	{
		// no selection
		m_pSelectedTemplate = NULL;
		return;
	}
	else
	{
		m_pSelectedTemplate = (CMultiDocTemplate*)m_listbox.GetItemData(nIndex);
		ASSERT_VALID(m_pSelectedTemplate);
		ASSERT_KINDOF(CMultiDocTemplate, m_pSelectedTemplate);
	}
	CDialog::OnOK();
}

void CFileNewDialog::OnLvnColumnclickListDoctype(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
	// TODO: Add your control notification handler code here
//	if(pNMLV->iItem != -1)
	{
		m_nSel = pNMLV->iItem;
	}

	GetTemplate();
	*pResult = 0;
}

void CFileNewDialog::OnLvnItemActivateListDoctype(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMIA = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	// TODO: Add your control notification handler code here
//	if(pNMIA->iItem != -1)
	{
		m_nSel = pNMIA->iItem;
	}
	GetTemplate();
	*pResult = 0;
}

void CFileNewDialog::OnNMDblclkListDoctype(NMHDR *pNMHDR, LRESULT *pResult)
{
	// TODO: Add your control notification handler code here
	LPNMITEMACTIVATE pNMIA = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
//	if(pNMIA->iItem != -1)
	{
		m_nSel = pNMIA->iItem;
	}
	*pResult = 0;
	OnOK();
}

void CFileNewDialog::GetTemplate(void)
{
	if (m_nSel == -1)
	{
		// no selection
		m_pSelectedTemplate = NULL;
	}
	else
	{
		m_pSelectedTemplate = (CMultiDocTemplate*)m_listbox.GetItemData(m_nSel);
		ASSERT_VALID(m_pSelectedTemplate);
		ASSERT_KINDOF(CMultiDocTemplate, m_pSelectedTemplate);
	}
}

void CFileNewDialog::OnNMClickListDoctype(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMIA = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
//	if(pNMIA->iItem != -1)
	{
		m_nSel = pNMIA->iItem;
	}
	GetTemplate();
	*pResult = 0;
}
