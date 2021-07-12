/****************************************************************************************************************
(C) Copyright 2004 Zuoliu Ding.  All Rights Reserved.
SepComboBox.cpp: Implementation file
Created by:      01/30/2004, Zuoliu Ding
Note:            For a Combo box with Separators
Ref:             http://support.microsoft.com/default.aspx?scid=kb;en-us;Q174667
****************************************************************************************************************/

#include "stdafx.h"
#include "LineStaticBox.h"
#include "LineComboBox.h"

// CLineComboBox

IMPLEMENT_DYNAMIC(CLineStaticBox, CStatic)

const int nHorzMargin = 1;

CLineStaticBox::CLineStaticBox():
   m_nPenStyle(PS_SOLID),
   m_crColor(RGB(64, 64, 64)),
   m_nBottomMargin(2),
   m_nSepWidth(1),
   m_nHorizontalMargin(2)
{
}

CLineStaticBox::~CLineStaticBox()
{
}


BEGIN_MESSAGE_MAP(CLineStaticBox, CStatic)
   ON_WM_CTLCOLOR()
   ON_WM_DESTROY()
END_MESSAGE_MAP()

// CLineComboBox message handlers

HBRUSH CLineStaticBox::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
//   if (nCtlColor == CTLCOLOR_EDIT || nCtlColor == CTLCOLOR_LISTBOX)
 //  {
          CRect r;
		  CString strText = "Line Sample";
	   if (nCtlColor == CTLCOLOR_STATIC)
	   {
		   //[ASCII 160][ASCII 160][ASCII 160]Edit control
		   if (m_SampleBox->GetSafeHwnd() == NULL)
			   m_SampleBox->SubclassWindow(pWnd->GetSafeHwnd());
		   m_SampleBox->GetWindowRect(&r);
	   }


      CPen pen(m_nPenStyle, m_nSepWidth, m_crColor), *pOldPen;
      pOldPen = pDC->SelectObject(&pen);

      {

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
      //   }
     // }

      pDC->SelectObject(pOldPen);
   }

   // TODO:  Return a different brush if the default is not desired
   //HBRUSH hbr = CComboBox::OnCtlColor(pDC, pWnd, nCtlColor);
   //return hbr;      // (HBRUSH)COLOR_WINDOW;   
   return CStatic::OnCtlColor(pDC, pWnd, nCtlColor);
}

void CLineStaticBox::OnDestroy()
{
   if (m_SampleBox->GetSafeHwnd() != NULL)
	   m_SampleBox->UnsubclassWindow();

   CStatic::OnDestroy();
}

   