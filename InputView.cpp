// This is a part of the Microsoft Foundation Classes C++ library.
// Copyright (c) Microsoft Corporation.  All rights reserved.
//
// This source code is only intended as a supplement to the
// Microsoft Foundation Classes Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding the
// Microsoft Foundation Classes product.

#include "stdafx.h"
#include "TopoGraphicxGIS.h"
#include "MainFrm.h"
#include "InputView.h"
#include "tpms\tpms.h"
#include "tpms\UnitConvert.h"
#include "tpms\IntDataEntry.h"
#include "UserDefines.h"

int InID = 2;

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CInputBar

CInputViewBar::CInputViewBar()
{
	m_CurrentRow = 0;
	m_DtInputValue = 0;
	m_bOpenCombo = FALSE;
	m_bOpenDTP = FALSE;

}

CInputViewBar::~CInputViewBar()
{
}

BEGIN_MESSAGE_MAP(CInputViewBar, CDockablePane)
	ON_WM_CREATE()
	ON_WM_SIZE()
	ON_WM_PAINT()
	ON_WM_SETFOCUS()
	ON_WM_LBUTTONDBLCLK()
//	ON_MESSAGE(WM_USER_GOTOROW, OnGotoRow) 
//	ON_MESSAGE(WM_USER_COPYOUTWIN, OnCopyInwin) 
	ON_MESSAGE(WM_USER_RESPONSE, OnGetResponse)
	ON_MESSAGE(WM_USER_READTIME, OnReadTime)
	ON_MESSAGE(WM_USER_READCOMBO, OnReadCombo)
	ON_MESSAGE(WM_USER_CONVERSION, OnConversionGraphic)
END_MESSAGE_MAP()


int CInputViewBar::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CDockablePane::OnCreate(lpCreateStruct) == -1)
		return -1;
	
/*
	CRect rectClient(0, 0, lpCreateStruct->cx, lpCreateStruct->cy);

	// Create Input pane:
	const DWORD dwStyle = ES_AUTOHSCROLL | ES_AUTOVSCROLL | ES_LEFT | ES_MULTILINE | WS_CHILD | WS_VISIBLE | WS_BORDER;

	if (!m_wndInput.Create(dwStyle, rectClient, this, 2))
	{
		TRACE0("Failed to create Input window\n");
		return -1;      // fail to create
	}
	*/
	m_wndInput.Create(this);

	CRect rectClient2(700, 5, 900, 300);
	const DWORD dwStyleDTP = DTS_LONGDATEFORMAT;

	if (!m_DtInputCtrl.Create(dwStyleDTP, rectClient2, this, 3))
	{
		TRACE0("Failed to create Input window\n");
		return -1;      // fail to create
	}
	const DWORD dwStyleCom = CBS_AUTOHSCROLL | CBS_SIMPLE | CBS_UPPERCASE;

	if (!m_CtrlInputItem.Create(dwStyleCom, rectClient2, this, 4))
	{
		TRACE0("Failed to create Input window\n");
		return -1;      // fail to create
	}
	m_CtrlInputItem.ShowWindow(m_bOpenCombo);
	m_DtInputCtrl.ShowWindow(m_bOpenDTP);
	
	UpdateFonts();

	m_wndInput.SetWindowText(_T("Ready:"));
	return 0;
}

void CInputViewBar::OnSize(UINT nType, int cx, int cy)
{
	CDockablePane::OnSize(nType, cx, cy);

	CRect rc;
	GetClientRect(rc);

	m_wndInput.SetWindowPos(NULL, rc.left + 1, rc.top + 1, rc.Width() - 2, rc.Height() - 2, SWP_NOACTIVATE | SWP_NOZORDER );
//	Invalidate();
	AdjusrHorzScroll(m_wndInput);
}

void CInputViewBar::AdjusrHorzScroll(CEdit& wndEditBox)
{
	
	CClientDC dc(this);
	CFont* pOldFont = dc.SelectObject(&afxGlobalData.fontRegular);

	int cxExtentMax = 0;

	for (int i = 0; i < wndEditBox.GetLineCount(); i ++)
	{
		int index = wndEditBox.LineIndex(i);// start of current line
		int linelength = m_wndInput.LineLength(index);
//		m_wndInput.GetLine(-1, s.GetBuffer(linelength), linelength);

		cxExtentMax = max(cxExtentMax, linelength);
	}


	dc.SelectObject(pOldFont);
}

void CInputViewBar::OnPaint()
{
	
	CPaintDC dc(this); // device context for painting

	CRect rectTree;
	m_wndInput.GetWindowRect(rectTree);
	ScreenToClient(rectTree);

	rectTree.InflateRect(1, 1);
	dc.Draw3dRect(rectTree, ::GetSysColor(COLOR_3DSHADOW), ::GetSysColor(COLOR_3DSHADOW));
	
}

void CInputViewBar::OnSetFocus(CWnd* pOldWnd)
{
	CDockablePane::OnSetFocus(pOldWnd);
	m_wndInput.SetFocus();
}

void CInputViewBar::UpdateFonts()
{
	m_wndInput.SetFont(&afxGlobalData.fontRegular);
}

void CInputViewBar::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	CDockablePane::OnLButtonDblClk(nFlags, point);
	CString sn, s; 

#pragma region CurrentLine
	int index = m_wndInput.LineIndex();// start of current line
	int linelength = m_wndInput.LineLength(index);
	if (linelength <= 0)
	{
		s.Empty();
		return;
	}
	m_wndInput.GetLine(-1, s.GetBuffer(linelength), linelength);
	s = s.Left(linelength);
#pragma endregion

	int n; 
	if(( n = s.Find(_T("row"))) == -1)
		return;
	n+=3;
	while (s[n] != ':')
	{
		sn+=s[n];
		n++;
	}
	m_CurrentRow = s2i(sn);
	s.ReleaseBuffer(linelength);

	// TODO: Add your message handler code here and/or call default
	CMDIFrameWndEx* pMainFrame = DYNAMIC_DOWNCAST(CMDIFrameWndEx, GetTopLevelFrame());

	if (pMainFrame != NULL )
	{
			EData* ed = new EData;
			ed->DInteger.high = 0;
			ed->DInteger.low = 0;
			ed->DInteger.res = 40;
			COPYDATASTRUCT cds;
			cds.cbData = sizeof(int);
			cds.dwData = (ULONG_PTR)ed;// filling Input window
			cds.lpData = &m_CurrentRow;
			LPARAM lParam = (LONG)&cds;
			WPARAM wParam = (WPARAM)this->m_hWnd;
			pMainFrame->SendMessage(WM_COPYDATA, wParam, lParam);
			delete ed;
	}

}

void CInputViewBar::GetPrompt()
{
	CString str = _T("\r\n") + m_Prompts + _T("\r\n") + m_DefaultEntry;
	m_wndInput.AddString(str);

//	CString str = m_Prompts + m_DefaultEntry;
//	m_DefaultEntry.Empty();
//	int pl = str.GetLength();
//	int index = m_wndInput.LineIndex();
//	m_wndInput.SetSel(index, index);
//	m_wndInput.ReplaceSel(str.GetBuffer(pl));
}

/// <summary>
/// This will get input from a cliet window to be shown its windowt Pane
///	 pfroWnd sends message to and receives data from this window object
/// sets the prompt and receives data
/// rmsg is the index for processing received data
/// rmsg2 will be sent to the window processing the data
/// m_DefaultEntry string may be set before calling GetInput
/// m_Prompts = prompts[0];
/// See details in help.
/// </summary>
/// <param name="prompts">The Prompt text for input isuued by client window</param>
/// <param name="code">int* to input several items</param>
/// <param name="code">code[0] to input projection type</param>
/// <param name="code">code[1] to input geometry type for prompt for drawing</param>
/// <param name="code">code[2] to input the serial number of input request</param>
/// <param name="code">code[3] to input the no of times of prompts</param>
/// <param name="code">code[4, ...] for other things (reserved for now)</param>
/// <param name="rmsg2">The Window Message to use for returning results to client window</param>
/// <param name="pfroWnd">CWin object of windows client Window making input request</param>
/// <param name="NoofInput>The total number of elements to input per prompt line</param>
/// <param name="NoofInput>separate individaul items by coma, use space for multiple input termination</param>
/// <param name="NoofInput>and Enter to end request</param>
/// <param name="oldValues>Send previous entries back here for continous request</param>
void CInputViewBar::GetInput(CStringArray& prompts, int * code, UINT rmsg2, CWnd* pfroWnd, int NoofInput, double* oldValues)
{
	// pfroWnd sends message to and receives data from this window object
	// sets the prompt and receives data
	// rmsg is the index for processing received data
	// rmsg2 will be sent to the window processing the data
	// m_DefaultEntry string may be set before calling GetInput
	//m_Prompts = prompts[0];

	if (m_Prompts.CompareNoCase(prompts[0]) != 0)
	{// no response unless previous prompt has been discharged
		m_wndInput.SetFocus();

		if (m_DefaultEntry.IsEmpty())
			m_DefaultEntry = _T(">");
		m_b1stItem = FALSE;
		m_wndInput.m_xy.SetSize(0);// empty point3d array 
		m_wndInput.m_nTotalPrompts = code[3];
		m_wndInput.m_Prompts.Append(prompts);
		m_wndInput.m_pIndex = code[2];
		m_wndInput.m_RMsg2 = rmsg2;
		m_wndInput.m_pfroWnd = pfroWnd;
		m_wndInput.m_NoOfInput = NoofInput;
		m_wndInput.m_nProjectionType = code[0];//ProjectionType
		m_wndInput.m_nGeometryType = code[1];//Geometry Type
		m_wndInput.m_pExValues = oldValues;// NULL if there is previous entry
		m_CtrlInputItem.ShowWindow(m_bOpenCombo);
		m_DtInputCtrl.ShowWindow(m_bOpenDTP);
		ShowPane(TRUE, FALSE, FALSE);
/*
		bool k = prompts[0].Find(_T("Lat")) < 0;
		if (code[2] > 0)
		{   
			CString s2a(_T(""));// (_T("(x"));
			if (k)
			{
				s2a = _T("(x");
				s2a.Append(i2s(code[2]));
				s2a.Append(_T(",y"));
				s2a.Append(i2s(code[2]));
				s2a.Append(_T(")"));

			}
			else
			{
				s2a = _T("(Lat");
				s2a.Append(i2s(code[2]));
				s2a.Append(_T(",Lon"));
				s2a.Append(i2s(code[2]));
				s2a.Append(_T(")"));

			}
			int n = prompts[0].ReverseFind('(');
			prompts[0] = prompts[0].Left(n);
			prompts[0].Append(s2a);
		}
		*/
		//CString s(_T("\r\n") + prompts[0] + _T("\r\n") + m_DefaultEntry);
		m_wndInput.AddString(_T("\r\n") + prompts[0] + _T("\r\n") + m_DefaultEntry);
	}


}

LRESULT CInputViewBar::OnReadTime(WPARAM wParam, LPARAM lParam)
{
	m_bOpenDTP = !m_bOpenDTP;
	return 0;
}
LRESULT CInputViewBar::OnReadCombo(WPARAM wParam, LPARAM lParam)
{
	m_bOpenCombo = !m_bOpenCombo;
	return 0;

}
LRESULT CInputViewBar::OnConversionGraphic(WPARAM wParam, LPARAM lParam)
 {
	 CUnitConvert uc;
	 if (uc.DoModal() == IDOK)
	 {
		 m_wndInput.AddString(uc.m_Result);
	 }
	 return 0;
 }
LRESULT CInputViewBar::OnGetResponse(WPARAM wParam, LPARAM lParam)
 {
	 int nResponseSize = int(wParam);
	 CStringArray* strArray = (CStringArray*)(lParam);
	 m_Responses.RemoveAll();

	 for (int i = 0; i < nResponseSize; i++)
		 m_Responses.Add(strArray->GetAt(i));
	 strArray->RemoveAll();
	 delete strArray;

	 return 0;
 }
LRESULT CInputViewBar::OnPurge(WPARAM wParam, LPARAM lParam)
 {
	 m_wndInput.OnPurge();
	 return 0;
 }

/////////////////////////////////////////////////////////////////////////////
// CInputList1

CInputEdit::CInputEdit(CWnd* pParent):CEdit()
	,m_previousTextLength(0)
	,m_bCanUndo(FALSE)
    ,m_str(_T("Ready:"))
	,m_InputString(_T(""))
	,m_nProjectionType(1)
    ,m_nGeometryType(1)
	,m_nPrompts(0)
	,m_nTotalPrompts(1)
	,m_pExValues(NULL)
{

}

CInputEdit::~CInputEdit()
{
}

BOOL CInputEdit::Create(CWnd* pParent)
{
	// Create Input pane:
	CRect rectClient(0, 0, 0, 0);
	const DWORD dwStyle = ES_AUTOHSCROLL | ES_AUTOVSCROLL | ES_LEFT | ES_MULTILINE | WS_CHILD | WS_VISIBLE | WS_BORDER;

	if (!CEdit::Create(dwStyle, rectClient, pParent, 2))
	{
		TRACE0("Failed to create Input window\n");
		return -1;      // fail to create
	}
	return 1;

}

BEGIN_MESSAGE_MAP(CInputEdit, CEdit)
	ON_WM_CONTEXTMENU()
	ON_WM_CHAR()
	ON_WM_WINDOWPOSCHANGING()
	ON_COMMAND(ID_EDIT_CUT, &CInputEdit::OnEditCut)
	ON_UPDATE_COMMAND_UI(ID_EDIT_CUT, &CInputEdit::OnUpdateEditCut)
	ON_COMMAND(ID_EDIT_CUT, &CInputEdit::OnEditDelete)
	ON_UPDATE_COMMAND_UI(ID_EDIT_CUT, &CInputEdit::OnUpdateEditDelete)
	ON_COMMAND(ID_EDIT_REDO, &CInputEdit::OnEditRedo)
	ON_UPDATE_COMMAND_UI(ID_EDIT_REDO, &CInputEdit::OnUpdateEditRedo)
	ON_COMMAND(ID_EDIT_UNDO, &CInputEdit::OnEditUndo)
	ON_UPDATE_COMMAND_UI(ID_EDIT_UNDO, &CInputEdit::OnUpdateEditUndo)
	ON_COMMAND(ID_EDIT_COPY, &CInputEdit::OnEditCopy)
	ON_UPDATE_COMMAND_UI(ID_EDIT_COPY, &CInputEdit::OnUpdateEditCopy)
	ON_COMMAND(ID_EDIT_PASTE, &CInputEdit::OnEditPaste)
	ON_UPDATE_COMMAND_UI(ID_EDIT_PASTE, &CInputEdit::OnUpdateEditPaste)
	ON_COMMAND(ID_EDIT_CLEAR, &CInputEdit::OnEditClear)
	ON_COMMAND(ID_OUTPUT_GOTO_ERROR, OnInputGotoError)
	ON_COMMAND(ID_VIEW_INPUT, &CInputEdit::OnViewInput)
	ON_CONTROL_REFLECT(LBN_DBLCLK, &CInputEdit::OnLbnDblclk)
	ON_WM_LBUTTONDBLCLK()
//	ON_WM_RBUTTONDOWN()
	ON_COMMAND(ID_POPUP_GOTOROW, &CInputEdit::OnPopupGotorow)
	ON_COMMAND(ID_POPUP_CONVERSION, &CInputEdit::OnPopupConversion)
	ON_COMMAND(ID_POPUP_TEXTFONT, &CInputEdit::OnPopupTextfont)
	ON_COMMAND(ID_POPUP_SAVE, &CInputEdit::OnPopupSave)
	ON_COMMAND(ID_POPUP_OPEN, &CInputEdit::OnPopupOpen)
END_MESSAGE_MAP()
/////////////////////////////////////////////////////////////////////////////
// CInputEdit message handlers

void CInputEdit::OnContextMenu(CWnd* /*pWnd*/, CPoint point)
{
	CMenu menu;
	menu.LoadMenu(IDR_POPUP_INPUT);

	CMenu* pSumMenu = menu.GetSubMenu(0);

	if (AfxGetMainWnd()->IsKindOf(RUNTIME_CLASS(CMDIFrameWndEx)))
	{
		CMFCPopupMenu* pPopupMenu = new CMFCPopupMenu;

		if (!pPopupMenu->Create(this, point.x, point.y, (HMENU)pSumMenu->m_hMenu, FALSE, TRUE))
			return;

		((CMDIFrameWndEx*)AfxGetMainWnd())->OnShowPopupMenu(pPopupMenu);
		UpdateDialogControls(this, FALSE);
	}

	SetFocus();
}

void CInputEdit::OnEditCopy()
{
	/*
        if ((GetStyle() & LBS_NOTIFY) == LBS_NOTIFY) 
           if (CWnd* pParent = GetParent()) 
               pParent->SendMessage(WM_USER_COPYINWIN, 0, 0); 
		*/
		// Copy all of the text to the clipboard.
	GetSel(m_nStartChar, m_nEndChar);
	if (m_nStartChar == 0)
		SetSel(0, -1);
	CEdit::Copy();
}
void CInputEdit::OnUpdateEditCopy(CCmdUI *pCmdUI)
{
	// TODO: Add your command update UI handler code here
}
void CInputEdit::OnEditClear()
{
	/*
        if ((GetStyle() & LBS_NOTIFY) == LBS_NOTIFY) 
           if (CWnd* pParent = GetParent()) 
               pParent->SendMessage(WM_USER_INWINCLEAR, 0, 0); 
		*/
		// Delete all of the text.
	SaveUndoText();
	CEdit::SetSel(0, -1);
	CEdit::Clear();

}
void CInputEdit::OnUpdateEditClear(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_str.GetLength() > 0);
}
void CInputEdit::OnEditRedo()
{
	CString strUndo;
	GetWindowText(strUndo);
	SetWindowText(m_strWindowTextUndo);
	m_strWindowTextUndo = strUndo;

}
void CInputEdit::OnUpdateEditRedo(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_bCanUndo);
}
void CInputEdit::OnEditPaste()
{
	CEdit::Paste();
	// TODO: Add your command handler code here
}
void CInputEdit::OnUpdateEditPaste(CCmdUI *pCmdUI)
{
	bool nodata = (m_nStartChar >= 0) & (m_nEndChar >= 0) & (m_nStartChar != m_nEndChar);
	pCmdUI->Enable(nodata);
	// TODO: Add your command update UI handler code here
}
void CInputEdit::OnEditUndo()
{
//	if (m_bCanUndo)
//	{
		CString strRedo;
		GetWindowText(strRedo);
		SetWindowText(m_strWindowTextUndo);
		m_strWindowTextUndo = strRedo;
//	}
}
void CInputEdit::OnUpdateEditUndo(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_bCanUndo);
	// TODO: Add your command update UI handler code here
}
void CInputEdit::OnEditCut()
{
	// Must check for selection. Otherwise undo would not work.
	GetSel(m_nStartChar, m_nEndChar);
	SaveUndoText();
//	if (nStartChar != nEndChar)
//	{
		CEdit::Cut();
//	}
}
void CInputEdit::OnUpdateEditCut(CCmdUI *pCmdUI)
{

	bool noselection = m_nStartChar != m_nEndChar;
	pCmdUI->Enable(noselection);
}
void CInputEdit::OnEditDelete()
{
	// Must check for selection. Otherwise undo would not work.
	GetSel(m_nStartChar, m_nEndChar);
	SaveUndoText();
//	if (nStartChar != nEndChar)
//	{
		CEdit::ReplaceSel(_T(""));
//	}
}
void CInputEdit::OnUpdateEditDelete(CCmdUI *pCmdUI)
{
	bool noselection = m_nStartChar != m_nEndChar;
	pCmdUI->Enable(noselection);

	// TODO: Add your command update UI handler code here
}

void CInputEdit::SaveUndoText()
{
	GetWindowText(m_strWindowTextUndo);
	m_bCanUndo = m_strWindowTextUndo.GetLength() > 0;
}
void CInputEdit::AddPoints()
{
	CString s = GetCurrentText();

	if (s.IsEmpty())
		return;
	CPoint3d p3d;
	int comaPos = 0;
	CString resToken = s.Tokenize(_T(","), comaPos);
	p3d.xx = s2d(resToken);

	resToken = s.Tokenize(_T(","), comaPos);
	p3d.yy = s2d(resToken);

	resToken = s.Tokenize(_T(","), comaPos);
	p3d.zz = s2d(resToken);

	m_xy.Add(p3d);
}

void CInputEdit::OnInputGotoError()
{
	// TODO: Add your command handler code here
}
BOOL CInputEdit::CheckInput()
{
	if (m_NoOfInput == -1)
		return TRUE;
	CString s = GetCurrentText();

	if (s.IsEmpty())
		return FALSE;

	CStringArray Responses;
	int curPos = 0;
	CString resToken = s.Tokenize(_T(" ,"), curPos);
	while (resToken != _T(""))
	{
		Responses.Add(resToken);
		resToken = s.Tokenize(_T(" ,"), curPos);
	};
	if (Responses.GetCount() < m_NoOfInput)
	{
		CString msg = _T("Check input entry: ")	+ s;
		msg.Append(_T("\r\n"));
		msg.Append(_T("Minimum ") + (CString)i2s(m_NoOfInput) + _T(" entries expected"));
		AfxMessageBox(msg);
		return FALSE;
	}
	return TRUE;
}

void CInputEdit::OnViewInput()
{
	CDockablePane* pParentBar = DYNAMIC_DOWNCAST(CDockablePane, GetOwner());
	CMDIFrameWndEx* pMainFrame = DYNAMIC_DOWNCAST(CMDIFrameWndEx, GetTopLevelFrame());

	if (pMainFrame != NULL && pParentBar != NULL)
	{
		pMainFrame->SetFocus();
		pMainFrame->ShowPane(pParentBar, TRUE, FALSE, TRUE);
		pMainFrame->RecalcLayout();

	}
}

void CInputEdit::OnPopupSave()
{
	// TODO: Add your command handler code here
	TCHAR szFilters[] = _T("Text Files (*.txt)|*.txt|ALL Files (*.*)|*.*||");
	CFileDialog fileDlg(TRUE, _T("txt"), _T("*.txt"), OFN_CREATEPROMPT | OFN_HIDEREADONLY, szFilters, this);


	CStdioFile f1;
	if (!f1.Open(fileDlg.GetPathName(), CFile::modeCreate | CFile::modeWrite | CFile::typeText))
	{
		TRACE(_T("Unable to open file\n"));
	}
	CString txt;
	GetWindowText(txt);
	f1.WriteString(txt);
}

void CInputEdit::OnPopupOpen()
{
	TCHAR szFilters[] = _T("Text Files (*.txt)|*.txt|ALL Files (*.*)|*.*||");
	CFileDialog fileDlg(TRUE, _T("txt"), _T("*.txt"), OFN_CREATEPROMPT | OFN_HIDEREADONLY, szFilters, this);


	CStdioFile f1;
	if (!f1.Open(fileDlg.GetPathName(), CFile::modeCreate | CFile::modeWrite | CFile::typeText))
	{
		TRACE(_T("Unable to open file\n"));
	}
	CString txt;
	f1.ReadString(txt);
	SetWindowText(txt);

}

void CInputEdit::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	switch (nChar)
	{
	case VK_RETURN:
 		if (m_nPrompts < m_nTotalPrompts)
		{// should have used spacebar
			EditSpaceInput();
			return;
		}
		EditInput();
		break;
	case VK_BACK:
		deleteChar();
		break;
	case VK_SPACE:
		if (m_nTotalPrompts == -1)
		{
			EditFirstInput();
		}
		else
		{
		    EditSpaceInput();
		}
		break;
	default:
	{
		if (nChar >= 32)
		{

			if (::GetKeyState(VK_CONTROL) & 0x8000)
			{
				return;// interprete somewhere
			}
			else
			{
				//if (m_nPrompts == m_nTotalPrompts)
				//	return; // request satified, no need for additional chars
				m_str.AppendChar(nChar);
				m_bCanUndo = TRUE;
				SetWindowText(m_str);
				SaveUndoText();
				SetSel(-1);

			}
		}
	}
	}
}
int CInputEdit::CountEditChars()
{
	int nChars = 0;
	for (int i = 0; i < GetLineCount(); i++)
		nChars += LineLength();
	return nChars;
}
/// <summary>
/// This will get input from the Input Pane
/// and send to requesting window with RMsg2
/// user to read from CStringArray m_Responses
/// </summary>
void CInputEdit::EditInput()
{
	int nComas = 0;
	CString s = GetCurrentText();
	for (int i = 0; i < s.GetLength(); i++)
		if (s[i] == ',') nComas++;

	if (nComas < m_NoOfInput - 1)
	{
		MessageBox(_T("Check Input, Hint:separate items by ,(comma)"), _T("Error"), MB_OK);
		return;
	}

	// not expected input, return
		if(!CheckInput())
			return;

		m_InputString += GetCurrentText();
		if (m_InputString.IsEmpty())
				return;
		m_InputString.Remove('>');
		AddPoints();
		m_Responses.SetSize(0);
		if (m_pExValues)
		{
			m_Responses.Add(d2s(m_pExValues[0]));
			m_Responses.Add(d2s(m_pExValues[1]));
		}
		int curPos = 0;
		CString resToken = m_InputString.Tokenize(_T(" ,"), curPos);
		while (resToken != _T(""))
		{
			m_Responses.Add(resToken);
			resToken = m_InputString.Tokenize(_T(" ,"), curPos);
		};

		if (m_pfroWnd)
		{
			int l = m_Responses.GetCount();
			int h = m_nGeometryType;
			int* code = new int[3];
			code[0] = l;
			code[1] = h;
			code[2] = m_nProjectionType;
			//code[3] = 0;
			WPARAM wParam = (WPARAM)code;// (WPARAM)MAKELONG(l, h);
			//LPARAM lParam = (LPARAM)&m_Responses;
			LPARAM lParam = (LPARAM)&m_xy;
			m_pfroWnd->SendMessage(m_RMsg2, wParam, lParam);
			delete[] code;
			return;
		}

		if ((GetStyle() & LBS_NOTIFY) == LBS_NOTIFY)
		{
			WPARAM wParam = (WPARAM)m_Responses.GetCount();
			LPARAM lParam = (LPARAM)&m_Responses;

			if (CWnd* pParent = GetParent())
				pParent->SendMessage(WM_USER_RESPONSE, wParam, lParam);
		}

}
void CInputEdit::EditSpaceInput()
{
	int nComas = 0;
	CString s = GetCurrentText();
	for (int i = 0; i < s.GetLength(); i++)
		if (s[i] == ',') nComas++;

	if (nComas < m_NoOfInput - 1)
	{
		MessageBox(_T("Check Input, Hint:separate items by ,(comma)"), _T("Error"), MB_OK);
		return;
	}
	AddPoints();
	if (m_nPrompts >= m_nTotalPrompts)
	{
		Beep(523, 500);
		return;
	}

	m_nPrompts++;// will only come here with space bar

	if (m_nPrompts < m_nTotalPrompts /*&& m_nTotalPrompts != 1*/)
	{

		m_InputString += GetCurrentText() + _T(",");

		if (m_Prompts.GetSize() > m_nPrompts)
		{
			m_Prompts[m_nPrompts].Append(_T("\r\n>"));
		}
		else
		{
			m_Prompts.Add(_T("Enter coordinates of next point"));
			m_Prompts[m_nPrompts].Append(_T("\r\n>"));
		}
		if (m_Prompts[m_nPrompts].Find(_T("next point")) > 0)
		{
			CString str; str.Format(_T("%d"), m_nPrompts);
			CString s(_T("point")); s+=str;
			s.Append(_T("(x,y)"));
			m_Prompts[m_nPrompts].Replace(_T("next point"), s);
			//	m_Prompts[m_nPrompts] = m_Prompts[m_nPrompts].Left(n);
			//	CString s2a(_T("(x,y) of Point"));
			//	s2a.Append(i2s(m_nPrompts + 1)); 
			//	m_Prompts[m_nPrompts].Append(s2a);
		}
		AddString(_T("\r\n") + m_Prompts[m_nPrompts]);// next prompt
	}

}
void CInputEdit::EditFirstInput()
{

	m_NoOfInput = 1;
	m_nPrompts++;// will only come here with space bar
	CString s = GetCurrentText();
	//s.Replace(_T(">"), _T(""));
	m_nTotalPrompts = s2i(s) + 1;
	m_InputString += s + _T(",");
	m_Prompts[m_nPrompts].Append(_T("\r\n>"));
	AddString(_T("\r\n") + m_Prompts[m_nPrompts]);
}
void CInputEdit::deleteChar()
{
		// Undo the last operation, if possible. 
		//if (m_bCanUndo)
		//	OnEditUndo();
		int p1, p2;
		GetSel(p1, p2);
		GetWindowText(m_str);
		m_str = m_str.Left(m_str.GetLength() - 1);
		GetWindowText(m_str);
		SetSel(p1 - 1, p1 - 1, FALSE);
		SaveUndoText();

}
CString CInputEdit::GetCurrentText()
{
	CString s;
	int c = GetLineCount();

	int len = LineLength(LineIndex(c-1));
	GetLine(c-1, s.GetBuffer(len), len);
	s.Replace(_T(">"), _T(""));

	if (len <= 0)
	{
		s.Empty();
		return s;
	}
	s.ReleaseBuffer(len);
	return s;;

}
void CInputEdit::AddString(CString str)
{
	m_str.Append(str);
	SetWindowText(m_str);
	SetFocus();
	SetSel(-1);

}
void CInputEdit::OnLbnDblclk()
{
	m_bDblClkOnItem = FALSE; 
}
void CInputEdit::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default

		m_bDblClkOnItem = FALSE; 
        CEdit::OnLButtonDblClk(nFlags, point); 
        if (!m_bDblClkOnItem) 
            if ((GetStyle() & LBS_NOTIFY) == LBS_NOTIFY) 
                if (CWnd* pParent = GetParent()) 
                    pParent->SendMessage( WM_LBUTTONDBLCLK);
}
/*
void CInputEdit::OnRButtonDown(UINT nFlags, CPoint point)
{

}
*/
void CInputEdit::OnPopupGotorow()
{
	// TODO: Add your command handler code here
	CIntDataEntry ide;
	ide.SetWindowText(_T("Row Data Entry"));
	ide.m_DataHeader.SetWindowText(_T("Enter Row"));
	if(ide.DoModal() == IDOK)
	{
		WPARAM wParam = ide.m_intData;
        if ((GetStyle() & LBS_NOTIFY) == LBS_NOTIFY) 
           if (CWnd* pParent = GetParent()) 
               pParent->SendMessage(WM_USER_GOTOROW, wParam, 0); 
	}
}
void CInputEdit::OnSetFocus(CWnd* pOldWnd)
{
	//set the input prompt string
//	CreateSolidCaret(8, 8);
	int p1, p2;
	GetSel(p1, p2);
	SetWindowText(m_str);
	SetSel(p1, p1, FALSE);
}
void CInputEdit::DisplayCaret()
{
	// The index of the char to get information on. 
		SetSel(-1, -1);
	CreateGrayCaret(8, 8);
	ShowCaret();

}
void CInputEdit::OnPopupConversion()
{
	if ((GetStyle() & LBS_NOTIFY) == LBS_NOTIFY)
		if (CWnd* pParent = GetParent())
			pParent->SendMessage(WM_USER_CONVERSION, 0, 0);
}
void CInputEdit::OnPopupTextfont()
{
	// Get the characteristics of the currently selected font, if any.
	// Use same to set the CEdit text font
	m_oldFont = GetFont();

	CFontDialog dlg;
	LOGFONT lf;
	m_oldFont->GetLogFont(&lf);
	//_tcscpy(lf.lfFaceName,_T("Arial"));
    wcscpy_s(lf.lfFaceName, sizeof(lf.lfFaceName), L"Arial");
	m_font = new CFont();
	if (dlg.DoModal() == IDOK)
	{
		dlg.GetCurrentFont(&lf);		
	}	// TODO: Add your command handler code here
	
	memcpy(&lf, dlg.m_cf.lpLogFont, sizeof(LOGFONT));
	m_font->CreateFontIndirect(&lf);
	SetFont(m_font);
	SetFocus();
// Change Text Color
//	CDC* dc = CEdit::GetDC();
//	dc->SetTextColor(dlg.GetColor());
//	CEdit::Invalidate();
}
void CInputEdit::OnPurge()
{
	// Delete all of the text.
	SetSel(0, -1);
	Clear();
}
