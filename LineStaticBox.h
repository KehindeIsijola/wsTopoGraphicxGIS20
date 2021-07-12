/****************************************************************************************************************
****************************************************************************************************************/

#pragma once

#include <afxtempl.h>

// CLineStaticBox
class CLineStaticBox : public CStatic
{
   DECLARE_DYNAMIC(CLineStaticBox)

   int         m_nHorizontalMargin;
   int         m_nBottomMargin;
   int         m_nSepWidth;
   int         m_nPenStyle;
   COLORREF    m_crColor;

public:
   static CStatic* m_SampleBox;
	CLineStaticBox();
	virtual ~CLineStaticBox();


   void SetSepLineStyle(int iSep) { m_nPenStyle = iSep; }
   void SetSepLineColor(COLORREF crColor) { m_crColor = crColor; }
   void SetSepLineWidth(int iWidth) { m_nSepWidth = iWidth; }
   void SetBottomMargin(int iMargin) { m_nBottomMargin = iMargin; }
   void SetHorizontalMargin(int iMargin) { m_nHorizontalMargin = iMargin; }

protected:
   DECLARE_MESSAGE_MAP()

public:
   afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
   afx_msg void OnDestroy();
};


