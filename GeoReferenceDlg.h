#pragma once


// CGeoReferenceDlg dialog
#pragma once

#ifdef _DEBUG
	#using <Debug/GeoReference.dll>
#else
	#using <release/GeoReference.dll>
#endif

using namespace GeoReference;

class CGeoReferenceDlg : public CWinFormsDialog<UserControl2>
{
	DECLARE_DYNAMIC(CGeoReferenceDlg)

public:
	CGeoReferenceDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CGeoReferenceDlg();

// Dialog Data
	enum { IDD = IDD_DLG_GEOREFERENCER };
   // ...
   // Data member for the .NET User Control:
   CWinFormsControl<GeoReference::UserControl2> m_ctrl2;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
// delegate map
public:
    BEGIN_DELEGATE_MAP( CGeoReferenceDlg )
    EVENT_DELEGATE_ENTRY( OnClick, System::Object^, System::EventArgs^ )
    EVENT_DELEGATE_ENTRY( OnCancel, System::Object^, System::EventArgs^ )
    END_DELEGATE_MAP()

	DECLARE_MESSAGE_MAP()
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();

	void OnCancel( System::Object^ sender, System::EventArgs^ e );	
	void OnClick( System::Object^ sender, System::EventArgs^ e );	
	virtual BOOL OnInitDialog();
};
