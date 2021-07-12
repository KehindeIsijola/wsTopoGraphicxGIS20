// InputBox.cpp : implementation file
//

#include "stdafx.h"
#include "Resource.h"
#include "Resource.hm"
#include "InputBox.h"
#include "UnitConvert.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE

static char THIS_FILE[] = __FILE__;
#endif
static DWORD helpArray[] = {
IDC_EDIT_INPUT, HIDC_EDIT_INPUT,
IDC_COMBO_INPUT,HIDC_COMBO_INPUT,
IDC_DATETIMEPICKER_INPUT,HIDC_DATETIMEPICKER_INPUT,
	0,0
							};
#include "..\UserDefines.h"

/////////////////////////////////////////////////////////////////////////////
// CInputBox dialog implementation

CInputBox::CInputBox(CWnd* pParent /*=NULL*/)
	: CDialog(CInputBox::IDD, pParent)
{
	//{{AFX_DATA_INIT(CInputBox)
	m_DtInputValue = 0;
	m_InputText = _T("");
	//}}AFX_DATA_INIT
	//ASSERT(pParent != NULL);
	m_pCaret.x = 0;
	m_pCaret.y = 0;
	m_b1stItem = FALSE;
	m_currentIndex = 0;
	m_DefaultEntry = _T("");
	m_Prompts = _T("");
	m_strItem = _T("");
	m_bOpenCombo = FALSE;
	m_bOpenDTP = FALSE;
	m_pIndex = -1;
	Create(IDD, pParent);
	
}


void CInputBox::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CInputBox)
	DDX_Control(pDX, IDC_DATETIMEPICKER_INPUT, m_DtInputCtrl);
	DDX_Control(pDX, IDC_COMBO_INPUT, m_CtrlInputItem);
	DDX_Control(pDX, IDC_EDIT_INPUT, m_InputTextCtrl);
	DDX_DateTimeCtrl(pDX, IDC_DATETIMEPICKER_INPUT, m_DtInputValue);
	DDX_Text(pDX, IDC_EDIT_INPUT, m_InputText);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CInputBox, CDialog)
	//{{AFX_MSG_MAP(CInputBox)
	ON_NOTIFY(DTN_CLOSEUP, IDC_DATETIMEPICKER_INPUT, OnCloseupDatetimepickerInput)
	ON_EN_SETFOCUS(IDC_EDIT_INPUT, OnSetfocusEditInput)
	ON_EN_CHANGE(IDC_EDIT_INPUT, OnChangeEditInput)
	ON_NOTIFY(DTN_USERSTRING, IDC_DATETIMEPICKER_INPUT, OnUserstringDatetimepickerInput)
	ON_NOTIFY(DTN_DATETIMECHANGE, IDC_DATETIMEPICKER_INPUT, OnDatetimechangeDatetimepickerInput)
	ON_CBN_SELCHANGE(IDC_COMBO_INPUT, OnSelchangeComboInput)
	ON_CBN_EDITUPDATE(IDC_COMBO_INPUT, OnEditupdateComboInput)
	ON_COMMAND(ID_FORMAT_FONT, OnFormatFont)
	ON_WM_SIZE()
	ON_WM_HELPINFO()
	ON_NOTIFY(NM_SETFOCUS, IDC_DATETIMEPICKER_INPUT, OnSetfocusDatetimepickerInput)
	ON_BN_CLICKED(IDC_BUTTON_HELP, OnButtonHelp)
	ON_WM_KILLFOCUS()
	ON_WM_CANCELMODE()
	ON_BN_CLICKED(IDOK, OnClickedOk)
	ON_WM_SHOWWINDOW()
	ON_BN_CLICKED(IDC_RADIO_UC, OnRadioUc)
	ON_BN_CLICKED(IDC_RADIO_NC, OnRadioNc)
	ON_BN_CLICKED(IDC_RADIO_LC, OnRadioLc)
	ON_EN_UPDATE(IDC_EDIT_INPUT, OnUpdateEditInput)
	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_USER_SET_RESPONSE, OnSetResponse) 
	ON_MESSAGE(WM_USER_PURGE, OnPurge) 
	ON_COMMAND(ID_CONVERSION_GRAPHIC, &CInputBox::OnConversionGraphic)
	ON_NOTIFY(NM_THEMECHANGED, IDC_EDIT_INPUT, &CInputBox::OnNMThemeChangedEditInput)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CInputBox message handlers


BOOL CInputBox::OnInitDialog() 
{
	CDialog::OnInitDialog();

	// TODO: Add extra initialization here
	CString ucase,lcase, dcase;
	ucase.LoadString(IDS_UPPERCASE);
	lcase.LoadString(IDS_LOWERCASE);
	dcase.LoadString(IDS_NORMALKEY);
	GetDlgItem (IDC_RADIO_NC)->SetWindowText(dcase);
	GetDlgItem (IDC_RADIO_UC)->SetWindowText(ucase);
	GetDlgItem (IDC_RADIO_LC)->SetWindowText(lcase);
	CheckDlgButton(IDC_RADIO_NC, TRUE);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CInputBox::OnDatetimechangeDatetimepickerInput(NMHDR* /*pNMHDR*/, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here
	
	*pResult = 0;
	timechange();
}


void CInputBox::OnUserstringDatetimepickerInput(NMHDR* /*pNMHDR*/, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here
	*pResult = 0;
	timechange();		
}


void CInputBox::OnSetfocusDatetimepickerInput(NMHDR* /*pNMHDR*/, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here
	
	*pResult = 0;
	timechange();
}


void CInputBox::OnSelchangeComboInput() 
{
	combochange();
}

void CInputBox::OnEditupdateComboInput() 
{
	combochange();
}

void CInputBox::OnCloseupDatetimepickerInput(NMHDR* /*pNMHDR*/, LRESULT* pResult) 
{
	m_pCMCC = m_DtInputCtrl.GetMonthCalCtrl ();
	m_pCMCC->GetCurSel (m_DtInputValue);
	*pResult = 0;
}


void CInputBox::OnSetfocusEditInput() 
{
	//set the input prompt string
	m_InputTextCtrl.CreateGrayCaret(8, 8);
	m_InputTextCtrl.ShowCaret();
}

void CInputBox::OnChangeEditInput() 
{
	if(m_bOpenCombo)
	{
		UpdateData();
		int s, i, l = m_InputText.GetLength();
		s =	m_InputText.ReverseFind('\r');
		i = m_InputText.Find(',', s);
		if(i == -1)
			i =	m_InputText.Find(' ', s);
		if(i == -1)
			i =	m_InputText.Find('\\', s);
		i++;
		if(l == i)
		{
			m_strItem = _T("");
			m_ItemIndex = i;
		}
			
		m_strItem = m_InputText.Right(l - m_ItemIndex);
		m_CtrlInputItem.SelectString(-1, m_strItem);
	}
	
}


void CInputBox::combochange()
{
	if (m_CtrlInputItem.IsWindowVisible())
	{
		CString str, s = m_InputText;
		s.Replace(_T("/"), _T("\\"));

		int l = s.GetLength(), i = m_CtrlInputItem.GetCurSel();
		if(i == -1)
			return;
		m_CtrlInputItem.GetLBText (i,str);
		if(str.IsEmpty())
			return;
		if(l - m_InputTextCtrl.LineLength())
		{
			m_InputText += str;
		}
		else
		{
			if(s[l-1] == ',' || s[l-1] == ' ' || s[l-1] == '\\')
				m_InputText += str;
			else
				m_InputText += ","+str;
		}
		
		UpdateData(FALSE);
		m_InputTextCtrl.ScrollWindow(1, 1);
	}
}

void CInputBox::timechange()
{
	if (m_DtInputCtrl.IsWindowVisible())
	{

		CString str;
		str.Format(_T("%d %d %d"),m_DtInputValue.GetYear(),\
		m_DtInputValue.GetMonth(),m_DtInputValue.GetDay());
		m_InputText += str;
		UpdateData(FALSE);
		m_InputTextCtrl.ScrollWindow(1, 1);
	}
}


void CInputBox::OnFormatFont() 
{
	CFontDialog fontdlg;
	if(fontdlg.DoModal() == IDOK)
	{
		fontdlg.GetCurrentFont(&m_logfont);
	}	
}


void CInputBox::OnSize(UINT nType, int cx, int cy) 
{
	CDialog::OnSize(nType, cx, cy);
	m_InputTextCtrl.MoveWindow(10, 40, cx - 10, cy - 50);

	
}

BOOL CInputBox::OnHelpInfo(HELPINFO* pHelpInfo) 
{
if (pHelpInfo->iContextType == HELPINFO_WINDOW)
	{
		CString s = AfxGetApp()->m_pszHelpFilePath;
		s += "::/afx_inputbox.htm";
		return ::HtmlHelp((HWND)pHelpInfo->hItemHandle, s,	HH_TP_HELP_WM_HELP,	NULL) 	!= NULL;
	}
	return CDialog::OnHelpInfo(pHelpInfo);
}


 void CInputBox::OnUpdateEditInput() 
 {
 	CString s;// ps = m_Prompts;
	int il =  m_currentIndex + m_Prompts.GetLength()+1;
	/*
	HLOCAL h = m_InputTextCtrl.GetHandle();
	m_InputText = (LPCTSTR) ::LocalLock(h);
	::LocalUnlock(h);
	*/
	int c, l;
 	UpdateData();
 	l = m_InputText.GetLength();
 	c = m_InputText.GetAt(m_InputText.GetLength()-1);
//	if(c == 0x08)// backspace
	{
		if(m_InputText.GetLength() < il)
		{
		// Undo the last operation, if possible. 
		if (m_InputTextCtrl.CanUndo())			
			m_InputTextCtrl.Undo();		
			return;
		}
	}
	if(c == 10)//Enter key pressed
 	{
		s = m_InputText.Right(m_InputText.GetLength() - il-1);
 		if(s.IsEmpty())
 			return;
 		m_Responses.SetSize(0);
 		int n = 0, curPos = 0;
		CString resToken= s.Tokenize(_T(" ,"),curPos);
		while (resToken != _T(""))
		{
			m_Responses.Add(resToken);
			resToken = s.Tokenize(_T(" ,"), curPos);
			n++;
		};
 		OnRadioNc();
 		m_InputText.Remove('>');
		m_currentIndex = m_InputText.GetLength();
 		CheckDlgButton(IDC_RADIO_NC, TRUE);
 		CheckDlgButton(IDC_RADIO_UC, FALSE);
 		CheckDlgButton(IDC_RADIO_LC, FALSE);
 		CDialog::ShowWindow(SW_MINIMIZE);
 		m_pfroWnd->SendMessage(m_RMsg2, m_RMsg);
 	}
 }

void CInputBox::SetPrompt(CString& prompts, UINT rmsg, UINT rmsg2, CWnd* pfroWnd)
{
	CDialog::ShowWindow(SW_RESTORE);

	m_Prompts = prompts;
	if(!m_DefaultEntry.IsEmpty())
	{
		m_DefaultEntry.Remove('\r');
		m_DefaultEntry.Remove('\n');
		m_DefaultEntry.TrimLeft();
		m_DefaultEntry.TrimRight();
	}

	m_b1stItem = FALSE;
	m_RMsg = rmsg;
	m_RMsg2 = rmsg2;
	m_pfroWnd = pfroWnd;
	m_CtrlInputItem.ShowWindow(m_bOpenCombo);
	m_DtInputCtrl.ShowWindow(m_bOpenDTP);

}
void CInputBox::GetInput(CString& prompts, UINT rmsg, UINT rmsg2, CWnd* pfroWnd)
{
	// pfroWnd sends message to and receives data from this window object
	// sets the prompt and receives data
	// rmsg is the index for processing received data
	// rmsg2 will be sent to the window processing the data
	// m_DefaultEntry string may be set before calling GetInput

	if(m_Prompts.CompareNoCase(prompts) != 0)
	{// no response unless previous prompt has been discharged
	CDialog::ShowWindow(SW_RESTORE);
	m_Prompts = prompts;
	if(m_DefaultEntry.IsEmpty())
		m_DefaultEntry = _T(">");
	m_b1stItem = FALSE;
	m_RMsg = rmsg;
	m_RMsg2 = rmsg2;
	m_pfroWnd = pfroWnd;
	m_CtrlInputItem.ShowWindow(m_bOpenCombo);
	m_DtInputCtrl.ShowWindow(m_bOpenDTP);
	//SendMessage(WM_USER_SET_RESPONSE);
	GetPrompt();
}


}

void CInputBox::GetPrompt()
{
	CString str = m_Prompts + m_DefaultEntry;
	m_DefaultEntry.Empty();
	int pl = str.GetLength();
	OnRadioNc();
	m_InputTextCtrl.SetSel(m_currentIndex, m_currentIndex);
	m_InputTextCtrl.ReplaceSel( str.GetBuffer(pl) );

}

void CInputBox::OnButtonHelp() 
{
	CString s = AfxGetApp()->m_pszHelpFilePath;
	s += "::/afx_inputbox.htm";
	::HtmlHelp(NULL, s,	HH_DISPLAY_TOPIC,	0);
	
}

void CInputBox::OnKillFocus(CWnd* pNewWnd) 
{
	CDialog::OnKillFocus(pNewWnd);
	
	
}

void CInputBox::OnCancelMode() 
{
	
	DestroyWindow();
	
}

LRESULT CInputBox::OnSetResponse(WPARAM /*wParam*/, LPARAM /*lParam*/)
{
		if(m_Prompts != GetCurrentText())// not to repeat unused prompt
			GetPrompt();// get the first prompt
		return 0;
}

LRESULT CInputBox::OnPurge(WPARAM wParam, LPARAM lParam)
{
	int m, lc, index;
	lc = m_InputTextCtrl.GetLineCount() - 1;// current line index
 	index = m_InputTextCtrl.LineIndex(lc - 2);// start of prompt line
	m = m_InputText.GetLength();
 	m_InputTextCtrl.SetSel(index , m);
 	m_InputTextCtrl.Clear();
 	UpdateData();
	m_Prompts.Empty();
    if(lc - 4 < 0)
		return 0;
	m_InputTextCtrl.GetLine(lc-4, m_Prompts.GetBuffer(61), 61);
	m_Prompts.ReleaseBuffer();
//	CDialog::ShowWindow(SW_MINIMIZE);
	return 0;
}

void CInputBox::PostNcDestroy() 
{
	// TODO: Add your specialized code here and/or call the base class
	delete this;
	CDialog::PostNcDestroy();
}


void CInputBox::OnClickedOk() 
{
	m_InputText+="\r\n";
	UpdateData(FALSE);
	OnUpdateEditInput();
	
}

CString CInputBox::GetCurrentText()
{
	CString s;
	int index;
	index = m_InputTextCtrl.LineIndex();// start of current line
	m_linelength = m_InputTextCtrl.LineLength(index);
	if(m_linelength <= 0)
	{
		s.Empty();
		return s;
	}
	m_InputTextCtrl.GetLine(-1, s.GetBuffer(m_linelength),m_linelength);
	s = s.Left(m_linelength);
//	s.ReleaseBuffer(m_linelength);
	return s;

}
/*
int CInputBox::GetItemCount(CString s)
{
	if(s.IsEmpty())
		return 0;
	int n = 1;
	for(int i = 0; i < s.GetLength(); i++)
		{
			if(s[i] == ',' || s[i] == ' ' || s[i] == '\\' || s[i] == '\r')
					n++;
		}
	return n;
}
*/
void CInputBox::OnShowWindow(BOOL bShow, UINT nStatus) 
{
	if(nStatus == SW_PARENTOPENING)
		ShowWindow(SW_SHOWNOACTIVATE);
	else if(nStatus == SW_PARENTCLOSING)
		ShowWindow(SW_SHOWMINIMIZED);
	else
		CDialog::OnShowWindow(bShow, nStatus);
	// TODO: Add your message handler code here
	
}

void CInputBox::OnRadioUc() 
{
	DWORD dwRemove, dwAdd;
	dwRemove = ES_LOWERCASE;
	dwAdd = ES_UPPERCASE;
	m_InputTextCtrl.ModifyStyle( dwRemove, dwAdd);
	
}

void CInputBox::OnRadioNc() 
{
	DWORD dwRemove, dwAdd;
	dwRemove = ES_LOWERCASE | ES_UPPERCASE;
	dwAdd = 0;
	m_InputTextCtrl.ModifyStyle( dwRemove, dwAdd);

}

void CInputBox::OnRadioLc() 
{
	DWORD dwRemove, dwAdd;
	dwRemove = ES_UPPERCASE;
	dwAdd = ES_LOWERCASE;
	m_InputTextCtrl.ModifyStyle( dwRemove, dwAdd);
	
}


void CInputBox::OnConversionGraphic()
{
	CUnitConvert uc;
	if(uc.DoModal() == IDOK)
	{
		m_InputText= uc.m_Result;
	}
	// TODO: Add your command handler code here
}


void CInputBox::OnNMThemeChangedEditInput(NMHDR *pNMHDR, LRESULT *pResult)
{
	// This feature requires Windows XP or greater.
	// The symbol _WIN32_WINNT must be >= 0x0501.
	// TODO: Add your control notification handler code here
//NM_THEMECHANGED

	*pResult = 0;
	LPNMCHAR  lpnmc = (LPNMCHAR) pNMHDR->code;
}
