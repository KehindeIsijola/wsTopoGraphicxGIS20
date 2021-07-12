/****************************************************************************************************************
(C) Copyright 2004 Zuoliu Ding.  All Rights Reserved.
SepComboBox.cpp: Implementation file
Created by:      01/30/2004, Zuoliu Ding
Note:            For a Combo box with Separators
Ref:             http://support.microsoft.com/default.aspx?scid=kb;en-us;Q174667
****************************************************************************************************************/

#include "stdafx.h"
#include "MyPropertyPage1.h"
#include "LineComboBox.h"

#define WM_USER_APPLY_LINESTYLES (WM_USER + 59)

// CLineComboBox

IMPLEMENT_DYNAMIC(CLineComboBox, CComboBox)

const int nHorzMargin = 1;

CLineComboBox::CLineComboBox():
   m_isLineWidth(true),
   m_nPenStyle(PS_SOLID),
   m_crColor(RGB(64, 64, 64)),
   m_nBottomMargin(2),
   m_nSepWidth(1),
   m_nHorizontalMargin(2)
{
	
}

CLineComboBox::~CLineComboBox()
{
}


BEGIN_MESSAGE_MAP(CLineComboBox, CComboBox)
   ON_WM_CTLCOLOR()
   ON_WM_DESTROY()
END_MESSAGE_MAP()

// CLineComboBox message handlers

HBRUSH CLineComboBox::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
          CRect r;
		  CString strText;
		  int nIndex = GetCurSel();
	   if (nCtlColor == CTLCOLOR_EDIT)
	   {
		   //[ASCII 160][ASCII 160][ASCII 160]Edit control
		   if (m_edit.GetSafeHwnd() == NULL)
			   m_edit.SubclassWindow(pWnd->GetSafeHwnd());
		   m_edit.GetWindowRect(&r);
	   }
	   else if (nCtlColor == CTLCOLOR_LISTBOX)
	   {
		   //ListBox control
		   if (m_listbox.GetSafeHwnd() == NULL)
			   m_listbox.SubclassWindow(pWnd->GetSafeHwnd());
		     m_listbox.GetItemRect(nIndex, &r);
	   }

 		  GetLBText(nIndex, strText);
     int   /*nIndex,*/ n = m_listbox.GetCount();

      CPen pen(m_nPenStyle, m_nSepWidth, m_crColor), *pOldPen;
      pOldPen = pDC->SelectObject(&pen);

      {

		  if (m_isLineWidth)
			  SetSepLineWidth(nIndex);
		  else
			  SetSepLineStyle(nIndex);

		  //		pDC->FillSolidRect(r, GetSysColor(COLOR_HIGHLIGHT));
			// Draw text label:
			//-----------------
		  pDC->SetBkMode(TRANSPARENT);
			CRect rectText = r; 
			rectText.DeflateRect(nHorzMargin, 0);
			rectText.right = rectText.left + afxGlobalData.GetTextWidth();// *4;

			pDC->DrawText(strText, rectText, DT_SINGLELINE | DT_VCENTER);

			//-----------
			// Draw line:
			//-----------
			CRect rectLine = r;
			rectLine.left = rectText.right;
			rectLine.DeflateRect(nHorzMargin, 0);
			int x1 = rectLine.TopLeft().x;
			int y1 = rectLine.TopLeft().y - rectLine.Height() / 2;
			int x2 = rectLine.BottomRight().x;
			int y2 = y1;// rectLine.BottomRight().y + rectLine.Height() / 2;

			pDC->MoveTo(x1, y1);
            pDC->LineTo(x2, y2);

			CPropertyPage* pPage = STATIC_DOWNCAST(CPropertyPage, GetParent());
			CMyPropertyPage2* pmyPage = DYNAMIC_DOWNCAST(CMyPropertyPage2, pPage);
		//	if(m_lineStaticBox)
			pmyPage->SendMessage(WM_USER_APPLY_LINESTYLES);

      pDC->SelectObject(pOldPen);
   }

   return CComboBox::OnCtlColor(pDC, pWnd, nCtlColor);
}

void CLineComboBox::OnDestroy()
{
   if (m_edit.GetSafeHwnd() != NULL)
	   m_edit.UnsubclassWindow();
   if (m_listbox.GetSafeHwnd() != NULL)
	   m_listbox.UnsubclassWindow();

   CComboBox::OnDestroy();
}

   
void CLineComboBox::SetSeparator(int iSep) 
{ 
   if (!m_arySeparators.GetSize())
      AdjustItemHeight();

   m_arySeparators.Add(iSep); 
}

void CLineComboBox::AdjustItemHeight(int nInc/*=3*/)
{
   SetItemHeight(0, nInc+ GetItemHeight(0));
}
