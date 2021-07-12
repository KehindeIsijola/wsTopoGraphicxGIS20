#pragma once

/*
#ifdef _DEBUG
	#using <Debug/myProjectionViewer.dll>
#else
	#using <release/myProjectionViewer.dll>
#endif
*/
// CProjectionControl dialog

using namespace myProjectionViewer;

// ProjectionControl dialog
class CProjectionControl : public CWinFormsDialog<UserControl1>
{
	DECLARE_DYNAMIC(CProjectionControl)

public:
	CProjectionControl(CWnd* pParent = NULL);   // standard constructor
	virtual ~CProjectionControl();

// Dialog Data
	enum { IDD = IDD_PROJNCTRL_DLG };
   // ...
   // Data member for the .NET User Control:
    CWinFormsControl<myProjectionViewer::UserControl1> m_ctrl1;
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
public:
// delegate map
    BEGIN_DELEGATE_MAP( CProjectionControl )
    EVENT_DELEGATE_ENTRY( OnClick, System::Object^, System::EventArgs^ )
    EVENT_DELEGATE_ENTRY( OnCancel, System::Object^, System::EventArgs^ )
    END_DELEGATE_MAP()

//	virtual BOOL DestroyWindow();
	int m_epsgCode;
    CString m_WKT;
    CString m_str;
    CString Name;
    CString ProjectionName;
	
    bool IsLocal;
	DECLARE_MESSAGE_MAP()
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();

	void OnCancel( System::Object^ sender, System::EventArgs^ e );	
	void OnClick( System::Object^ sender, System::EventArgs^ e );	
	virtual BOOL OnInitDialog();
	};
