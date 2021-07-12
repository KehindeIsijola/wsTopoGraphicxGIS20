// PropGridDlg.cpp : implementation file
//

#include "stdafx.h"
#include "PropGridDlg.h"
using namespace std;

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CPropGridDlg dialog



CPropGridDlg::CPropGridDlg(CWnd* pParent /*=NULL*/)
: CDialog(CPropGridDlg::IDD, pParent)
{
  m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CPropGridDlg::DoDataExchange(CDataExchange* pDX)
{
  CDialog::DoDataExchange(pDX);
  DDX_Control(pDX, IDC_GRID, m_ctrlGrid);
}

BEGIN_MESSAGE_MAP(CPropGridDlg, CDialog)
  ON_WM_PAINT()
  ON_WM_QUERYDRAGICON()
  ON_BN_CLICKED(IDOK, OnBnClickedOk)
  ON_MESSAGE(WM_PG_ITEMCHANGED, OnItemChanged)
  ON_BN_CLICKED(IDC_COLLAPSE_ALL, OnBnClickedCollapseAll)
  ON_BN_CLICKED(IDC_EXPAND_ALL, OnBnClickedExpandAll)
  ON_BN_CLICKED(IDC_CUSTOM_COLORS, OnBnClickedCustomColors)
  ON_BN_CLICKED(IDC_CATEGORIZED, OnBnClickedCategorized)
  ON_BN_CLICKED(IDC_ALPHABETICAL, OnBnClickedAlphabetical)
  ON_BN_CLICKED(IDC_NOSORT, OnBnClickedNosort)
END_MESSAGE_MAP()


// CPropGridDlg message handlers

BOOL CPropGridDlg::OnInitDialog()
{
  CDialog::OnInitDialog();

  // Set the icon for this dialog.  The framework does this automatically
  //  when the application's main window is not a dialog
  SetIcon(m_hIcon, TRUE);			// Set big icon
  SetIcon(m_hIcon, FALSE);		// Set small icon
 vector<string> v;

#pragma region AutoCAD Settings
  HSECTION hs = m_ctrlGrid.AddSection("AutoCad Plot Setting");
 m_ctrlGrid.AddStringItem(hs, _T("BorderGap"), _T("10.0"));
 m_ctrlGrid.AddStringItem(hs, _T("PlanNo"), _T(""));
 m_ctrlGrid.AddStringItem(hs, _T("SurName"), _T("Kehinde O. Isijola, B.SC(Hons), M.SC, FNIS"));
 m_ctrlGrid.AddStringItem(hs, _T("TitleOfSurvey"), _T("Kehinde O. A. Isijola"));
 m_ctrlGrid.AddStringItem(hs, _T("Locality"), _T("Mowe"));
 m_ctrlGrid.AddStringItem(hs, _T("LGA"), _T("Obafemi//Owode Local Govt. Area"));
 m_ctrlGrid.AddStringItem(hs, _T("State//Province//Region"), _T("Ogun"));
 m_ctrlGrid.AddStringItem(hs, _T("DateOfSurvey"), _T(""));
  //	public float m_AreaListingTextSize = 1.2F;
   // a combo
 v.clear(),
 v.push_back("100");
 v.push_back("500");
 v.push_back("1000");
 v.push_back("2000");
 v.push_back("5000");
 m_ctrlGrid.AddComboItem(hs, "Scale", v, 1, true);
 //m_ctrlGrid.AddStringItem(hs, _T("Scale"), _T("500"));
 m_ctrlGrid.AddStringItem(hs, _T("dbTextSize"), _T("1.2"));
 m_ctrlGrid.AddStringItem(hs, _T("beaconIdTextSize"), _T("1.2"));
 m_ctrlGrid.AddStringItem(hs, _T("coordTextSize"), _T("1.5"));
 m_ctrlGrid.AddStringItem(hs, _T("PlanNoTextSize"), _T("1.5"));
 m_ctrlGrid.AddStringItem(hs, _T("SurNameTextSize"), _T("1.5"));
 m_ctrlGrid.AddStringItem(hs, _T("DateTextSize"), _T("1.5"));
 m_ctrlGrid.AddStringItem(hs, _T("TitleTextSize"), _T("2.0"));
 m_ctrlGrid.AddStringItem(hs, _T("TitleBuddyTextSize"), _T("1.5"));
 m_ctrlGrid.AddStringItem(hs, _T("PointStyle"), _T("0.8"));
 m_ctrlGrid.AddStringItem(hs, _T("OrientTextSize"), _T("1.2"));
 m_ctrlGrid.AddStringItem(hs, _T("ScaleTextSize"), _T("1.0"));
 m_ctrlGrid.AddStringItem(hs, _T("BlockPlotTextSize"), _T("1.0"));
 m_ctrlGrid.AddStringItem(hs, _T("GridIntervalY"), _T("50.0"));
 m_ctrlGrid.AddStringItem(hs, _T("GridIntervalX"), _T("50.0"));
 m_ctrlGrid.AddBoolItem(hs, _T("ShowArea"), true);
 m_ctrlGrid.AddStringItem(hs, _T("AreaListingTextSize"), _T("1"));
 m_ctrlGrid.AddStringItem(hs, _T("AreaTextSize"), _T("1"));
 m_ctrlGrid.AddStringItem(hs, _T("OrPlanItemsTextSize"), _T("1.2"));
 m_ctrlGrid.AddStringItem(hs, _T("RefPlanNo"), _T("XXXXXXX"));
 m_ctrlGrid.AddStringItem(hs, _T("Designation"), _T("Surveyor"));
 // a combo
 v.clear();
 v.push_back("metre");
 v.push_back("foot");
 v.push_back("km");
 v.push_back("yard");
 m_ctrlGrid.AddComboItem(hs, "Unit Of Length", v, 0, true);
  //m_ctrlGrid.AddStringItem(hs, _T("DistanceUnit"), _T("m"));
 v.clear();
 CString s;
 string strValue;

	 for (int i = 0; i <= 60; i = i++)
	 {
		 s.Format(_T("Utm Zone%d"), i); strValue = s;
		 v.push_back(strValue);
 }
	 m_ctrlGrid.AddComboItem(hs, "UTM Zone", v, 31, true);
	// m_ctrlGrid.AddStringItem(hs, _T("CoordinatesOrigin"), _T("UTM Zone31"));
	 m_ctrlGrid.AddTextItem(hs, _T("SurveyorsAdd"), _T("Kehinde Isijola And Co\r\nBlock D Plot 2 Road FSparklight Estate\r\nKm2, Lagos-Ibadan Express Road\r\nIsheri, Ogun State;Tel:08033027256"));
#pragma endregion
  // basic items
  hs = m_ctrlGrid.AddSection("Basic Items");
  m_ctrlGrid.AddStringItem(hs, "String", "A single line string item");
  m_ctrlGrid.AddTextItem(hs, "Text", "A multi line text item.\r\nSecond line...");
  m_ctrlGrid.AddStringItem(hs, "Disabled item", "A disabled item", false);
  m_ctrlGrid.AddIntegerItem(hs, "Integer", 10);
  m_ctrlGrid.AddIntegerItem(hs, "Formatted Integer", 8, "%d inches");
  m_ctrlGrid.AddDoubleItem(hs, "Double", 7.33);
  m_ctrlGrid.AddDoubleItem(hs, "Formatted Double", 10.25, "%gmm");
  m_ctrlGrid.AddBoolItem(hs, "Boolean", true);

  // custom items
  hs = m_ctrlGrid.AddSection("Custom Items");
  m_ctrlGrid.AddCustomItem(hs, "Custom In-place Edit", &m_item_serial);
  m_ctrlGrid.AddCustomItem(hs, "Custom Modal Edit", &m_item_rect);
  m_ctrlGrid.AddCustomItem(hs, "Ccustom Dropdown Edit", &m_item_tree);
  m_ctrlGrid.AddCustomItem(hs, "Full Custom Edit", &m_item_gradient);

  // more items inserted before the custom ones
  hs = m_ctrlGrid.AddSection("More Items", true, hs);

  // a combo
  v.push_back("English");
  v.push_back("French");
  v.push_back("German");
  v.push_back("Spanish");
  m_ctrlGrid.AddComboItem(hs, "Combo", v, 2, true);

  // some "simple"    
  m_ctrlGrid.AddDateItem(hs, "Date", COleDateTime::GetCurrentTime());
  m_ctrlGrid.AddDateItem(hs, "Formatted Date", COleDateTime::GetCurrentTime(), "%A, %d %B %Y");
  m_ctrlGrid.AddDateTimeItem(hs, "Date Time", COleDateTime::GetCurrentTime());
  m_ctrlGrid.AddColorItem(hs, "Color", RGB(255,156,12));
  m_ctrlGrid.AddFileItem(hs, "File", "C:\\AUTOEXEC.BAT", "All Files (*.*)|*.*||");
  m_ctrlGrid.AddFolderItem(hs, "Folder", "C:\\", "Select a folder");

  // a font
  LOGFONT lf;
  CFont font;
  font.CreatePointFont(80, "Tahoma");
  font.GetLogFont(&lf);
  m_ctrlGrid.AddFontItem(hs, "Font", lf, true);

  // customization
  hs = m_ctrlGrid.AddSection("Grid customization");
  m_hItemShade = m_ctrlGrid.AddBoolItem(hs, "Shade titles", m_ctrlGrid.GetShadeTitles());
  m_hItemLines = m_ctrlGrid.AddBoolItem(hs, "Draw lines", m_ctrlGrid.GetDrawLines());
  m_hItemGutter = m_ctrlGrid.AddBoolItem(hs, "Draw gutter", m_ctrlGrid.GetDrawGutter());
  m_hItemFocusDis = m_ctrlGrid.AddBoolItem(hs, "Focus disabled items", m_ctrlGrid.GetFocusDisabled());

  // stuff
  m_ctrlGrid.SetOkCancelStrings("OK", "Annuler");
  m_ctrlGrid.SetDateTimeStrings("Date", "Heure");

  // 
  ((CButton*)GetDlgItem(IDC_CATEGORIZED))->SetCheck(1);

  return TRUE;  // return TRUE  unless you set the focus to a control
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CPropGridDlg::OnPaint() 
{
  if (IsIconic())
  {
    CPaintDC dc(this); // device context for painting

    SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

    // Center icon in client rectangle
    int cxIcon = GetSystemMetrics(SM_CXICON);
    int cyIcon = GetSystemMetrics(SM_CYICON);
    CRect rect;
    GetClientRect(&rect);
    int x = (rect.Width() - cxIcon + 1) / 2;
    int y = (rect.Height() - cyIcon + 1) / 2;

    // Draw the icon
    dc.DrawIcon(x, y, m_hIcon);
  }
  else
  {
    CDialog::OnPaint();
  }
}

// The system calls this function to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CPropGridDlg::OnQueryDragIcon()
{
  return static_cast<HCURSOR>(m_hIcon);
}

void CPropGridDlg::OnBnClickedOk()
{
  //string strValue;
  //if (m_ctrlGrid.GetItemValue(m_hItem, strValue))
  //    AfxMessageBox((LPCTSTR)strValue.c_str()());
  OnOK();
}

LRESULT CPropGridDlg::OnItemChanged(WPARAM wParam, LPARAM lParam)
{
  string strValue;
  bool boolValue;
  int intValue;
  CString ss;
  if (wParam == m_hItemLines)
  {
    bool draw_lines;
    m_ctrlGrid.GetItemValue(m_hItemLines, draw_lines);
    m_ctrlGrid.SetDrawLines(draw_lines);
  }
  else if (wParam == m_hItemShade)
  {
    bool shade_titles;
    m_ctrlGrid.GetItemValue(m_hItemShade, shade_titles);
    m_ctrlGrid.SetShadeTitles(shade_titles);
  }
  else if (wParam == m_hItemGutter)
  {
    bool draw_gutter;
    m_ctrlGrid.GetItemValue(m_hItemGutter, draw_gutter);
    m_ctrlGrid.SetDrawGutter(draw_gutter);
  }
  else if (wParam == m_hItemFocusDis)
  {
    bool focus_disabled;
    m_ctrlGrid.GetItemValue(m_hItemFocusDis, focus_disabled);
    m_ctrlGrid.SetFocusDisabled(focus_disabled);
  }
  else if (wParam == m_hItemBorderGap)
  {
	  m_ctrlGrid.GetItemValue(m_hItemBorderGap, strValue);
	  theApp.WriteString(_T("BorderGap"), (LPCTSTR)strValue.c_str());
  }
  else if (wParam == m_hItemPlanNo)
  {
	  m_ctrlGrid.GetItemValue(m_hItemPlanNo, strValue);
	  theApp.WriteString(_T("PlanNo"), (LPCTSTR)strValue.c_str());
  }
  else if (wParam == m_hItemSurName)
  {
	  m_ctrlGrid.GetItemValue(m_hItemSurName, strValue);
	  theApp.WriteString(_T("SurName"), (LPCTSTR)strValue.c_str());
  }
  else if (wParam == m_hItemTitleOfSurvey)
  {
	  m_ctrlGrid.GetItemValue(m_hItemTitleOfSurvey, strValue);
	  theApp.WriteString(_T("TitleOfSurvey"), (LPCTSTR)strValue.c_str());
  }
  else if (wParam == m_hItemLocality)
  {
	  m_ctrlGrid.GetItemValue(m_hItemLocality, strValue);
	  theApp.WriteString(_T("Locality"), (LPCTSTR)strValue.c_str());
  }
  else if (wParam == m_hItemLGA)
  {
	  m_ctrlGrid.GetItemValue(m_hItemLGA, strValue);
	  theApp.WriteString(_T("LGA"), (LPCTSTR)strValue.c_str());
  }
 else if (wParam == m_hItemState)
  {
	  m_ctrlGrid.GetItemValue(m_hItemState, strValue);
	  theApp.WriteString(_T("State"), (LPCTSTR)strValue.c_str());
  }
else if (wParam == m_hItemDateOfSurvey)
  {
	  m_ctrlGrid.GetItemValue(m_hItemDateOfSurvey, strValue);
	  theApp.WriteString(_T("DateOfSurvey"), (LPCTSTR)strValue.c_str());
  }
else if (wParam == m_hItemScale)
  {
	  m_ctrlGrid.GetItemValue(m_hItemDateOfSurvey, intValue);
	  theApp.WriteInt(_T("Scale"), intValue);
  }
else if (wParam == m_hItemdbTextSize)
  {   
	  m_ctrlGrid.GetItemValue(m_hItemdbTextSize, strValue);
	  theApp.WriteString(_T("dbTextSize"), (LPCTSTR)strValue.c_str());
  }
else if (wParam == m_hItembeaconIdTextSize)
  {  
	  m_ctrlGrid.GetItemValue(m_hItembeaconIdTextSize, strValue);
	  theApp.WriteString(_T("beaconIdTextSize"), (LPCTSTR)strValue.c_str());
  }
else if (wParam == m_hItemcoordTextSize)
  {  
	  m_ctrlGrid.GetItemValue(m_hItemcoordTextSize, strValue);
	  theApp.WriteString(_T("coordTextSize"), (LPCTSTR)strValue.c_str());
  }
else if (wParam == m_hItemPlanNoTextSize)
  {   
	  m_ctrlGrid.GetItemValue(m_hItemPlanNoTextSize, strValue);
	  theApp.WriteString(_T("PlanNoTextSize"), (LPCTSTR)strValue.c_str());
  }
else if (wParam == m_hItemSurNameTextSize)
  {   
	  m_ctrlGrid.GetItemValue(m_hItemSurNameTextSize, strValue);
	  theApp.WriteString(_T("SurNameTextSize"), (LPCTSTR)strValue.c_str());
  }
else if (wParam == m_hItemDateTextSize)
  {   
	  m_ctrlGrid.GetItemValue(m_hItemDateTextSize, strValue);
	  theApp.WriteString(_T("DateTextSize"), (LPCTSTR)strValue.c_str());
  }
else if (wParam == m_hItemTitleTextSize)
  {   
	  m_ctrlGrid.GetItemValue(m_hItemTitleTextSize, strValue);
	  theApp.WriteString(_T("TitleTextSize"), (LPCTSTR)strValue.c_str());
}
else if (wParam == m_hItemTitleBuddyTextSize)
  {   
	  m_ctrlGrid.GetItemValue(m_hItemTitleBuddyTextSize, strValue);
	  theApp.WriteString(_T("TitleBuddyTextSize"), (LPCTSTR)strValue.c_str());
}
else if (wParam == m_hItemPointStyle)
  {   
	  m_ctrlGrid.GetItemValue(m_hItemPointStyle, strValue);
	  theApp.WriteString(_T("PointStyle"), (LPCTSTR)strValue.c_str());
}
else if (wParam == m_hItemOrientTextSize)
  {   
	  m_ctrlGrid.GetItemValue(m_hItemOrientTextSize, strValue);
	  theApp.WriteString(_T("OrientTextSize"), (LPCTSTR)strValue.c_str());
}
else if (wParam == m_hItemScaleTextSize)
  {  
	  m_ctrlGrid.GetItemValue(m_hItemScaleTextSize, strValue);
	  theApp.WriteString(_T("ScaleTextSize"), (LPCTSTR)strValue.c_str());
}
else if (wParam == m_hItemBlockPlotTextSize)
{   
	m_ctrlGrid.GetItemValue(m_hItemBlockPlotTextSize, strValue);
	theApp.WriteString(_T("BlockPlotTextSize"), (LPCTSTR)strValue.c_str());
}
else if (wParam == m_hItemGridIntervalY)
{   
	m_ctrlGrid.GetItemValue(m_hItemGridIntervalY, strValue);
	theApp.WriteString(_T("GridIntervalY"), (LPCTSTR)strValue.c_str());
}
else if (wParam == m_hItemGridIntervalX)
{   
	m_ctrlGrid.GetItemValue(m_hItemGridIntervalX, strValue);
	theApp.WriteString(_T("GridIntervalX"), (LPCTSTR)strValue.c_str());
}
else if (wParam == m_hItemShowArea)
{   
	m_ctrlGrid.GetItemValue(m_hItemShowArea, boolValue);
	theApp.WriteInt(_T("GridIntervalY"), boolValue);
}
else if (wParam == m_hItemAreaListingTextSize)
{   
	m_ctrlGrid.GetItemValue(m_hItemAreaListingTextSize, strValue);
	theApp.WriteString(_T("AreaListingTextSize"), (LPCTSTR)strValue.c_str());
}
else if (wParam == m_hItemAreaTextSize)
{   
	m_ctrlGrid.GetItemValue(m_hItemAreaTextSize, strValue);
	theApp.WriteString(_T("AreaTextSize"), (LPCTSTR)strValue.c_str());
}
else if (wParam == m_hItemOrPlanItemsTextSize)
{   
	m_ctrlGrid.GetItemValue(m_hItemOrPlanItemsTextSize, strValue);
	theApp.WriteString(_T("OrPlanItemsTextSize"), (LPCTSTR)strValue.c_str());
}
else if (wParam == m_hItemRefPlanNo)
{   
	m_ctrlGrid.GetItemValue(m_hItemRefPlanNo, strValue);
	theApp.WriteString(_T("RefPlanNo"), (LPCTSTR)strValue.c_str());
}
else if (wParam == m_hItemDesignation)
{   
	m_ctrlGrid.GetItemValue(m_hItemDesignation, strValue);
	theApp.WriteString(_T("Designation"), (LPCTSTR)strValue.c_str());
}
else if (wParam == m_hItemDistanceUnit)
{   
	m_ctrlGrid.GetItemValue(m_hItemDistanceUnit, strValue);
	theApp.WriteString(_T("DistanceUnit"), (LPCTSTR)strValue.c_str());
}
else if (wParam == m_hItemCoordinatesOrigin)
{   
	m_ctrlGrid.GetItemValue(m_hItemCoordinatesOrigin, strValue);
	theApp.WriteString(_T("CoordinatesOrigin"), (LPCTSTR)strValue.c_str());
}
else if (wParam == m_hItemSurveyorsAdd)
{   
	m_ctrlGrid.GetItemValue(m_hItemSurveyorsAdd, strValue);
	theApp.WriteString(_T("SurveyorsAdd"), (LPCTSTR)strValue.c_str());
}

  return 0;
}

void CPropGridDlg::OnBnClickedCollapseAll()
{
  m_ctrlGrid.ExpandAll(false);
}

void CPropGridDlg::OnBnClickedExpandAll()
{
  m_ctrlGrid.ExpandAll(true);
}

void CPropGridDlg::OnBnClickedCustomColors()
{
  CButton* pBtn = (CButton*) GetDlgItem(IDC_CUSTOM_COLORS);
  if (pBtn->GetCheck() == 0)
  {
    m_ctrlGrid.SetBackColor(GetSysColor(COLOR_WINDOW));
    m_ctrlGrid.SetShadeColor(GetSysColor(COLOR_3DFACE));
    m_ctrlGrid.SetTextColor(GetSysColor(COLOR_WINDOWTEXT));
    m_ctrlGrid.SetTitleColor(GetSysColor(COLOR_WINDOWTEXT));
  }
  else
  {
    m_ctrlGrid.SetBackColor(RGB(0xFF, 0xFF, 0xE0));
    m_ctrlGrid.SetShadeColor(RGB(0,187,94));
    m_ctrlGrid.SetTextColor(RGB(0,0,192));
    m_ctrlGrid.SetTitleColor(RGB(255,255,255));
  }
}

void CPropGridDlg::OnBnClickedCategorized()
{
  m_ctrlGrid.SetDisplayMode(CPropertyGrid::DM_CATEGORIZED);
  GetDlgItem(IDC_EXPAND_ALL)->EnableWindow(TRUE);
  GetDlgItem(IDC_COLLAPSE_ALL)->EnableWindow(TRUE);
}

void CPropGridDlg::OnBnClickedAlphabetical()
{
  m_ctrlGrid.SetDisplayMode(CPropertyGrid::DM_ALPHABETICAL);
  GetDlgItem(IDC_EXPAND_ALL)->EnableWindow(FALSE);
  GetDlgItem(IDC_COLLAPSE_ALL)->EnableWindow(FALSE);
}

void CPropGridDlg::OnBnClickedNosort()
{
  m_ctrlGrid.SetDisplayMode(CPropertyGrid::DM_NOSORT);
  GetDlgItem(IDC_EXPAND_ALL)->EnableWindow(FALSE);
  GetDlgItem(IDC_COLLAPSE_ALL)->EnableWindow(FALSE);
}
