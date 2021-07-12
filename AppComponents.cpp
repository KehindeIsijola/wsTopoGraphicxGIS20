// AppCompenents.cpp : implementation file
//

#include "stdafx.h"
#include "TopoGraphicxGIS.h"
#include "tpms\tpms.h"
#include "AppComponents.h"
#include "afxdialogex.h"


// AppCompenents dialog

IMPLEMENT_DYNAMIC(CAppComponents, CDialogEx)

CAppComponents::CAppComponents(CWnd* pParent /*=NULL*/)
	: CDialogEx(CAppComponents::IDD, pParent)
{

}

CAppComponents::~CAppComponents()
{
}

void CAppComponents::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_APP_COMPONENTS, m_listbox);
}


BEGIN_MESSAGE_MAP(CAppComponents, CDialogEx)
	ON_NOTIFY(LVN_ODSTATECHANGED, IDC_APP_COMPONENTS, &CAppComponents::OnLvnOdstatechangedAppComponents)
	ON_NOTIFY(LVN_GETINFOTIP, IDC_APP_COMPONENTS, &CAppComponents::OnLvnGetInfoTipAppComponents)
	ON_BN_CLICKED(IDOK, &CAppComponents::OnBnClickedOk)
END_MESSAGE_MAP()


// AppCompenents message handlers


BOOL CAppComponents::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	CTopoGraphicxGISApp* pApp = (CTopoGraphicxGISApp*)AfxGetApp(); 
		m_listbox.SetExtendedStyle(LVS_EX_TRACKSELECT |LVS_EX_CHECKBOXES|
			LVS_EX_ONECLICKACTIVATE | LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);

	int nTotal =pApp->m_Doc_TypeIDs.GetSize();
	for(int i = 0; i < nTotal; i++)
	{
		m_ImageList.Add(pApp->LoadIcon((UINT)pApp->m_Doc_TypeIDs.GetAt(i)));
	}

	int ret, r = 200;
	LVITEM lvitem;
	// fill in image lists
	m_listbox.SetImageList(&m_ImageList, LVSIL_SMALL);
	CString str;
	CString s/*, s0, s1*/;
	for(int i = 0; i < 2; i++)
	{
	ret = str.LoadString(IDS_NEWDOC_NAME + i);
	m_listbox.InsertColumn(i, str, LVCFMT_LEFT, (i + 1)*r,1);
	}

	int iItem = 0, iSubItem;
	if (iItem < nTotal)// && !s.IsEmpty())
		{
		for (iSubItem = 0; iSubItem < 2; iSubItem++)
		{

			lvitem.mask = LVIF_TEXT | (iSubItem == 0? LVIF_IMAGE : 0);
			lvitem.iSubItem = iSubItem;

			if(iSubItem == 1)
			//	s.LoadString(IDS_TOPOGRAPHICS_DTL + iItem);
			ret = s.LoadString((UINT)pApp->m_Doc_DetailsIDs.GetAt(iItem));
			lvitem.pszText = s.GetBuffer();

			if (iSubItem == 0)
				m_listbox.InsertItem(&lvitem); // insert new item
			else
				m_listbox.SetItem(&lvitem); // modify existing item (the sub-item text)
		}
	iItem++;
	}

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}


void CAppComponents::OnLvnOdstatechangedAppComponents(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVODSTATECHANGE pStateChanged = reinterpret_cast<LPNMLVODSTATECHANGE>(pNMHDR);
		*pResult = 0;
	// TODO: Add your control notification handler code here
	*pResult = 0;
}


void CAppComponents::OnLvnGetInfoTipAppComponents(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVGETINFOTIP pGetInfoTip = reinterpret_cast<LPNMLVGETINFOTIP>(pNMHDR);
		*pResult = 0;
	// TODO: Add your control notification handler code here
	*pResult = 0;
}


void CAppComponents::OnBnClickedOk()
{
		int nCount = m_listbox.GetItemCount();
        int select = 0;

        // Set the check state of every other item to TRUE and  
        // all others to FALSE. 
        for (int i = 0; i < nCount; i++)
        {
			select = i;
            if(m_listbox.GetCheck(i))// if checked, load module
				{
				
				EData* de = new EData();
				de->DInteger.high = 0;
				de->DInteger.low = 0;
				de->DInteger.res = 50;

				COPYDATASTRUCT cds;
				cds.cbData = sizeof(select);
				cds.dwData = (ULONG_PTR)de;
				cds.lpData = &select;
				LPARAM lParam = (LONG)&cds;
				WPARAM wParam = (LONG)this->m_hWnd;
				m_pParentWnd->SendMessage(WM_COPYDATA, wParam, lParam);
				delete de;
			}

        }
	// TODO: Add your control notification handler code here
	CDialogEx::OnOK();
}
