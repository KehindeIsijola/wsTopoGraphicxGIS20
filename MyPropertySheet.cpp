#include "stdafx.h"
//#include "resource.h"
#include "TopoGraphicxGIS.h"
#include "MyPropertySheet.h"
#include "UserDefines.h"
#include "tpms\tpms.h"
#include "MapData.h"

#define IDENTICAL_STRING 0

using namespace _MapWinGIS;
using namespace System;
using namespace System::Runtime::InteropServices;

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif
/////////////////////////////////////////////////////////////////////////////

IMPLEMENT_DYNAMIC(CMyPropertySheet, CMFCPropertySheet)

BEGIN_MESSAGE_MAP(CMyPropertySheet, CPropertySheet)
	//{{AFX_MSG_MAP(CMyPropertySheet)
	ON_COMMAND(ID_APPLY_NOW, OnApplyNow)
	//}}AFX_MSG_MAP
	ON_WM_CREATE()
END_MESSAGE_MAP()

CMyPropertySheet::CMyPropertySheet(CMFCPropertySheet::PropSheetLook look, CDMap* map, CMapData* pMapData,
								   UINT uiIconsResID, int cxIcon, int nSelectPage)
                                   : CMFCPropertySheet(IDS_MPROPERTYSHEET, NULL, nSelectPage)
{
	SetLook (look);

	if (uiIconsResID != 0)
	{
		SetIconsList (uiIconsResID, cxIcon);
	}
	    m_bPage1 = m_bPage2 = m_bPage3 = m_bPage4 = m_bPage5 = m_bPage6 = false;

	    m_pMapData = pMapData;
		m_map = map;
		pStr = "";

		AddPage(&m_Page1);
		AddPage(&m_Page2);
		AddPage(&m_Page3);
		AddPage(&m_Page4);
		AddPage(&m_Page5);
		AddPage(&m_Page6);
}

CMyPropertySheet::~CMyPropertySheet()
{
}



/////////////////////////////////////////////////////////////////////////////
// CMyPropertySheet message handlers


void CMyPropertySheet::OnDrawPageHeader (CDC* pDC, int nPage, CRect rectHeader)
{
//	return;
	rectHeader.top += 2;
	rectHeader.right -= 2;
	rectHeader.bottom -= 2;
	rectHeader.left += 2;

	pDC->FillRect (rectHeader, &afxGlobalData.brBtnFace);
	pDC->Draw3dRect (rectHeader, afxGlobalData.clrBtnShadow, afxGlobalData.clrBtnShadow);

	CDrawingManager dm (*pDC);
	dm.DrawShadow (rectHeader, 2);	
	CString strText;
	CString Str(pStr);
	if(nPage == 0)
		strText = Str + _T(": Properties of Tools that measure distance and bearing on the map");
	else if (nPage == 1)
		strText = Str + _T(": Properties of geometric items on the map");
	else if (nPage == 2)
		strText = Str + _T(": Settings that change appearance, behaviour and widgets on the map");
	else if (nPage == 3)
		strText = Str + _T(": Widgets and information that can be displayed on the map");
	else if (nPage == 4)
		strText = Str + _T(": Settings that control how data downloaded from TMS Servers is chached for fastter loading ");
	else if (nPage == 5)
		strText = Str + _T(": Settings related to the coordinate system and projection of the map and datasources ");


	CRect rectText = rectHeader;
	rectText.DeflateRect (10, 0);

	CFont* pOldFont = pDC->SelectObject (&afxGlobalData.fontBold);
	pDC->SetBkMode (TRANSPARENT);
	pDC->SetTextColor (afxGlobalData.clrBtnText);

	pDC->DrawText (strText, rectText, DT_SINGLELINE | DT_VCENTER);

	pDC->SelectObject (pOldFont);
}

void CMyPropertySheet::OnApplyNow()
{
	Default();

	CFrameWnd* pFrameWnd = STATIC_DOWNCAST(CFrameWnd, AfxGetMainWnd());
	CView* pView = pFrameWnd->GetActiveFrame()->GetActiveView();
	UiToModel(m_pMapData);
	m_Page1.SetModified(FALSE);
	m_Page2.SetModified(FALSE);
	m_Page3.SetModified(FALSE);
	m_Page4.SetModified(FALSE);
	m_Page5.SetModified(FALSE);
	m_Page6.SetModified(FALSE);
	SendMessage(PSM_CANCELTOCLOSE);
}

bool CMyPropertySheet::ModelToUi(int nPage)
{
	if (m_pMapData == nullptr)
		return false;
	VARIANT_BOOL pVal;
	double dpVal;

	if (nPage == 1)
	{
		AddNamesFromEnum(m_pMapData, m_pMapData->m_cAngleFormat, m_pMapData->m_AngleFormat, m_Page1.cmbAngleFormat);
		m_Page1.cmbAngleFormat.SetCurSel(0);

		AddNamesFromEnum(m_pMapData, m_pMapData->m_cBearingType, m_pMapData->m_BearingType, m_Page1.cmbBearingType);
		m_Page1.cmbBearingType.SetCurSel(0);

		AddNamesFromEnum(m_pMapData, m_pMapData->m_cLengthDisplayMode, m_pMapData->m_LengthDisplayMode, m_Page1.cmbLengthDisplayMode);
		m_Page1.cmbLengthDisplayMode.SetCurSel(0);

		AddNamesFromEnum(m_pMapData, m_pMapData->m_cAreaDisplayMode, m_pMapData->m_AreaDisplayMode, m_Page1.cmbAreaDisplayMode);
		m_Page1.cmbAreaDisplayMode.SetCurSel(0);
	}
	else if (nPage == 2)
	{
		AddItemsToLineCombo(m_pMapData, m_pMapData->m_cLineWidth, m_pMapData->m_LineWidth, m_Page2.cmbLineWidth);
		m_Page2.cmbLineWidth.SetCurSel(0);

		AddItemsToLineCombo(m_pMapData, m_pMapData->m_cLineStyle, m_pMapData->m_LineStyle, m_Page2.cmbLineStyle,false);
		m_Page2.cmbLineStyle.SetCurSel(0);
	}
	else if (nPage == 3)
	{
		AddNamesFromEnum(m_pMapData, m_pMapData->m_cZoomBoxStyle, m_pMapData->m_ZoomBoxStyle, m_Page3.cmbZoomBoxStyle);
		m_Page3.cmbZoomBoxStyle.SetCurSel(0);
		AddNamesFromEnum(m_pMapData, m_pMapData->m_cZoomBehaviour, m_pMapData->m_ZoomBehaviour, m_Page3.cmbZoomBehaviour);
		m_Page3.cmbZoomBehaviour.SetCurSel(0);
		AddNamesFromEnum(m_pMapData, m_pMapData->m_cMouseWheelDirection, m_pMapData->m_MouseWheelDirection, m_Page3.cmbMouseWheelDirection);
		m_Page3.cmbMouseWheelDirection.SetCurSel(0);
		AddNamesFromEnum(m_pMapData, m_pMapData->m_cCustomState, m_pMapData->m_CustomState, m_Page3.cmbAnimationOnZooming);
		m_Page3.cmbAnimationOnZooming.SetCurSel(0);
		AddNamesFromEnum(m_pMapData, m_pMapData->m_cCustomState, m_pMapData->m_CustomState, m_Page3.cmbInertiaOnPanning);
		m_Page3.cmbInertiaOnPanning.SetCurSel(0);
		AddNamesFromEnum(m_pMapData, m_pMapData->m_cResizeBehaviour, m_pMapData->m_ResizeBehaviour, m_Page3.cmbResizeBehaviour);
		m_Page3.cmbResizeBehaviour.SetCurSel(0);
	}
	else if (nPage == 4)
	{
		AddNamesFromEnum(m_pMapData, m_pMapData->m_cZoomBarVerbosity, m_pMapData->m_ZoomBarVerbosity, m_Page4.cmbZoomBarVerbosity);
		m_Page4.cmbZoomBarVerbosity.SetCurSel(0);
		AddNamesFromEnum(m_pMapData, m_pMapData->m_cScalebarUnits, m_pMapData->m_ScalebarUnits, m_Page4.cmbScalebarUnits);
		m_Page4.cmbScalebarUnits.SetCurSel(0);
		AddNamesFromEnum(m_pMapData, m_pMapData->m_cAngleFormat, m_pMapData->m_AngleFormat, m_Page4.cmbInfoAngleFormat);
		m_Page4.cmbInfoAngleFormat.SetCurSel(0);
		AddNamesFromEnum(m_pMapData, m_pMapData->m_cCoordinatesDisplay, m_pMapData->m_CoordinatesDisplay, m_Page4.cmbCoordinatesDisplayFormat);
		m_Page4.cmbCoordinatesDisplayFormat.SetCurSel(0);
	}
	else if (nPage == 5)
    {
		LPDISPATCH m_tiles = m_map->get_Tiles();
		struct ITiles* _tiles = nullptr;
		m_tiles->QueryInterface(IID_ITiles, (void**)&_tiles);
		_tiles->get_UseCache(tkCacheType::Disk, &pVal);
		int flag = pVal == 1 ? 1 : 0;
		m_Page5.m_bUseDiskChache = flag;


		_tiles->get_MaxCacheSize(tkCacheType::Disk, &dpVal);
		CString s;
		s.Format(_T("%f"), dpVal);
		s.Trim();

		m_Page5.m_editMaxFileSizeStr = s;
		m_Page5.m_editMinFileSizeStr = _T("50");

		m_Page5.m_bProxyAutodetect = _tiles->AutodetectProxy();
		m_Page5.m_bUseProxy = !m_Page5.m_bProxyAutodetect;

		BSTR strCache;
		_tiles->get_DiskCacheFilename(&strCache);
		m_Page5.m_editDbnameStr = CString(strCache);

		m_Page5.m_editBingKeyStr = CString( m_pMapData->GetBingApiKey());
    }
	else if (nPage == 6)
	{
		;
	}
	return true;
}

void CMyPropertySheet::UiToModel(CMapData* pMapData, int nPage)
{


	IShapeEditorPtr MapEditor;
	MapEditor.CreateInstance(__uuidof(ShapeEditor));
	MapEditor = m_map->GetShapeEditor();
	VARIANT_BOOL pVal;
	IMeasuringPtr Measuring;
	Measuring.CreateInstance(__uuidof(Measuring));
	Measuring = m_map->GetMeasuring();
//#using MapWinGIS:
	LPDISPATCH m_tiles = m_map->get_Tiles();
    struct ITiles* _tiles = nullptr;
    m_tiles->QueryInterface(IID_ITiles, (void**)&_tiles);

	if (m_bPage1)
	{
		#pragma region editing settings

				//	MapEditor->get_ShowBearing(&pVal);
				if (MapEditor->ShowBearing != m_Page1.m_chkShowBearing)
				{
					MapEditor->put_ShowBearing((VARIANT_BOOL)m_Page1.m_chkShowBearing);
				}
				//	pMapData->Show.ShowBearing = m_Page1.m_chkShowBearing;

				MapEditor->get_ShowLength(&pVal);
				if (MapEditor->ShowLength != (VARIANT_BOOL)m_Page1.m_chkShowLength)
				{
					MapEditor->put_ShowLength((VARIANT_BOOL)m_Page1.m_chkShowLength);
				}
	//			if (MapEditor->showShowTotalLength != (VARIANT_BOOL)m_Page1.m_chkShowLength)
	//			{
	//				MapEditor->put_ShowTotalLength((VARIANT_BOOL)m_Page1.m_chkShowLength);
	//			}
				//	pMapData->Show.ShowLength = m_Page1.m_chkShowLength;
				pMapData->Show.ShowTotalLength = m_Page1.m_chkShowTotalLength;
				if (MapEditor->ShowArea != m_Page1.m_chkShowArea)
				{
					MapEditor->ShowArea = m_Page1.m_chkShowArea;
				}

				//	if( MapEditor->get)
				//	pMapData->Show.ShowPoints = m_Page2.m_chkShowPoints;
				//	pMapData->Show.ShowPointLabels = m_Page2.m_chkShowPointLabels;

				if (MapEditor->AngleFormat != (tkAngleFormat)m_Page1.cmbAngleFormat.GetCurSel())
				{
					MapEditor->AngleFormat = (tkAngleFormat)m_Page1.cmbAngleFormat.GetCurSel();
				}


				//	pMapData->Angle.AngleFormat = s2i(m_Page1.m_cmbAngleFormat);
				if (MapEditor->LengthDisplayMode != (tkLengthDisplayMode)m_Page1.cmbLengthDisplayMode.GetCurSel())
				{
					MapEditor->put_LengthDisplayMode((tkLengthDisplayMode)m_Page1.cmbLengthDisplayMode.GetCurSel());
				}
				if (MapEditor->BearingType != (tkBearingType)m_Page1.cmbBearingType.GetCurSel())
				{
					MapEditor->put_BearingType((tkBearingType)m_Page1.cmbBearingType.GetCurSel());
				}

				if (MapEditor->LengthPrecision != (long)m_Page1.m_edLengthPrecision)
				{
					MapEditor->put_LengthPrecision((long)m_Page1.m_edLengthPrecision);
				}
				if (MapEditor->AreaPrecision != (long)m_Page1.m_edAreaPrecision)
				{
					MapEditor->put_LengthPrecision((long)m_Page1.m_edLengthPrecision);
				}
				if (MapEditor->AnglePrecision != (long)m_Page1.m_edBearingPrecision)
				{
					MapEditor->put_AnglePrecision((long)m_Page1.m_edBearingPrecision);
				}

				if (Measuring->AreaUnits != (tkAreaDisplayMode)m_Page1.cmbAreaDisplayMode.GetCurSel())
				{
					Measuring->put_AreaUnits((tkAreaDisplayMode)m_Page1.cmbAreaDisplayMode.GetCurSel());
				}
				if (Measuring->LengthUnits != (tkLengthDisplayMode)m_Page1.cmbLengthDisplayMode.GetCurSel())
				{
					Measuring->put_LengthUnits((tkLengthDisplayMode)m_Page1.cmbLengthDisplayMode.GetCurSel());
				}

				//	pMapData->Color.FillColor = m_Page1.clpFillColor.GetColor();
				//	pMapData->Color.LineColor = m_Page1.clpLineColor.GetColor();
				//	pMapData->Color.FillTransparency = m_Page1.m_wndColorPalette.GetColor();
				//	pMapData->Styles.LineWidth = s2i(m_Page1.m_cmbLineWidth) + 1;
				//	pMapData->Styles.LineStyle = s2i(m_Page1.m_cmbDashStyle);
		#pragma endregion
	}

	if(m_bPage2)
	{
		#pragma region EditorObjecrStyles
			if (MapEditor->FillColor != (COLORREF)m_Page2.clpFillColor.GetColor())
			{
				MapEditor->put_FillColor((OLE_COLOR)m_Page2.clpFillColor.GetColor());
			}

			if (MapEditor->LineColor != (OLE_COLOR)m_Page2.clpLineColor.GetColor())
			{
				MapEditor->put_FillColor((OLE_COLOR)m_Page2.clpLineColor.GetColor());
			}
			if (MapEditor->FillTransparency != (COLORREF)m_Page2.m_wndColorPalette.GetColor())
			{
				MapEditor->put_FillColor((OLE_COLOR)m_Page2.m_wndColorPalette.GetColor());
			}
			if (MapEditor->LineWidth != (float)m_Page2.cmbLineWidth.GetCurSel())
			{
				MapEditor->put_LineWidth((float)m_Page2.cmbLineWidth.GetCurSel());
			}

			if (Measuring->LineStyle != (tkDashStyle)m_Page2.cmbLineStyle.GetCurSel())
			{
				Measuring->put_LineStyle((tkDashStyle)m_Page2.cmbLineStyle.GetCurSel());
			}
			pMapData->Color.FillColor = m_Page2.clpFillColor.GetColor();
			pMapData->Color.LineColor = m_Page2.clpLineColor.GetColor();
		#pragma endregion
	}
	if (m_bPage3)
	{
		#pragma region page3 settings
			//page 3
			pMapData->Styles.MouseWheelDirection = s2i(m_Page3.m_cmbMouseWheelDirection);
			if (m_map->get_MapResizeBehavior() != (long)m_Page3.cmbResizeBehaviour.GetCurSel())
			{
				m_map->put_MapResizeBehavior((long)m_Page3.cmbResizeBehaviour.GetCurSel());
			}

			if (m_map->get_ZoomBehavior() != (long)m_Page3.cmbZoomBehaviour.GetCurSel())
			{
				m_map->put_ZoomBehavior((long)m_Page3.cmbZoomBehaviour.GetCurSel());
			}

			if (m_map->get_AnimationOnZooming() != (long)m_Page3.cmbAnimationOnZooming.GetCurSel())
			{
				m_map->put_AnimationOnZooming((long)m_Page3.cmbAnimationOnZooming.GetCurSel());
			}

			if (m_map->get_InertiaOnPanning() != (long)m_Page3.cmbInertiaOnPanning.GetCurSel())
			{
				m_map->put_InertiaOnPanning((long)m_Page3.cmbInertiaOnPanning.GetCurSel());
			}

			if (m_map->get_ReuseTileBuffer() != (BOOL)m_Page3.m_chkReuseTileBuffer)
			{
				m_map->put_ReuseTileBuffer((long)m_Page3.m_chkReuseTileBuffer);

			}
			if (m_map->get_BackColor() != (COLORREF)m_Page3.m_cmbBackColour)
			{
				m_map->put_BackColor((COLORREF)m_Page3.m_chkReuseTileBuffer);
			}
			if (m_map->get_ZoomBoxStyle() != (long)m_Page3.cmbZoomBoxStyle.GetCurSel())
			{
				m_map->put_ZoomBoxStyle((long)m_Page3.cmbZoomBoxStyle.GetCurSel());
			}

			//	pMapData->Color.BackColour = (COLORREF)m_Page3.m_cmbBackColour;
			//	pMapData->Styles.ZoomBoxStyle = s2i(m_Page3.m_cmbZoomBoxStyle);
		#pragma endregion
	}
	if (m_bPage4)
	{
		#pragma region page4 settings

			if (Measuring->AnglePrecision != (long)m_Page4.m_edit_MapAnglePrecision)
			{
				Measuring->AnglePrecision = (long)m_Page4.m_edit_MapAnglePrecision;
			}
			if (Measuring->AngleFormat != (long)m_Page4.cmbInfoAngleFormat.GetCurSel())
			{
				Measuring->AngleFormat = (tkAngleFormat)m_Page4.m_edit_MapAnglePrecision;
			}

			if (m_map->get_ShowCoordinatesFormat() != (long)m_Page4.cmbCoordinatesDisplayFormat.GetCurSel())
			{
				m_map->put_ShowCoordinatesFormat((long)m_Page4.cmbCoordinatesDisplayFormat.GetCurSel());
			}

			if (m_map->get_ScalebarUnits() != (long)m_Page4.cmbScalebarUnits.GetCurSel())
			{
				m_map->put_ScalebarUnits((long)m_Page4.cmbScalebarUnits.GetCurSel());
			}

			if (m_map->get_ZoomBarVerbosity() != (long)m_Page4.cmbZoomBarVerbosity.GetCurSel())
			{
				m_map->put_ShowRedrawTime((long)m_Page4.cmbZoomBarVerbosity.GetCurSel());
			}

			if ((BOOL)m_map->get_ShowRedrawTime() != m_Page4.m_chkShowRedrawTime)
			{
				m_map->put_ShowRedrawTime((long)m_Page4.m_chkShowRedrawTime);
			}

			if ((BOOL)m_map->get_ShowZoomBar() != m_Page4.m_chkShowZoombar)
			{
				m_map->put_ShowZoomBar((long)m_Page4.m_chkShowZoombar);

			}
			if ((BOOL)m_map->get_ShowScalebar() != m_Page4.m_chkShowScalebar)
			{
				m_map->put_ShowScalebar((long)m_Page4.m_chkShowScalebar);
			}
			if ((BOOL)m_map->get_ShowCoordinates() != m_Page4.m_chkShowMouseCoordinates)
			{
				m_map->put_ShowCoordinates(m_Page4.m_chkShowMouseCoordinates);
			}
		#pragma endregion
	}
	if (m_bPage5)
    {
		#pragma region page5 settings

					if(m_Page5.m_chkUseDiskChache.GetCheck())
						{
						_tiles->put_UseCache(tkCacheType::Disk, true);
						_tiles->put_DoCaching(tkCacheType::Disk, true);
						}
					else
						{
						_tiles->put_UseCache(tkCacheType::RAM, true);
						_tiles->put_DoCaching(tkCacheType::RAM, true);

						}

					if(m_Page5.m_chkUseProxy.GetCheck())
						{
						_tiles->put_ProxyAuthenticationScheme(tkProxyAuthentication::asBasic);
						CString Str;
						m_Page5.m_IpAddressOfProxyCtrl.GetWindowText(Str);
						_tiles->SetProxy((_bstr_t)Str, 0);
						VARIANT_BOOL retVal;
						_tiles->raw_SetProxyAuthentication((_bstr_t)m_Page5.m_editProxyUserStr, (_bstr_t)m_Page5.m_editProxyPswStr, (_bstr_t)Str, &retVal);
						}

					 if(m_Page5.m_chkAutoDetectProxy.GetCheck())
						_tiles->AutodetectProxy();
 
					   if(!m_Page5.m_editDbnameStr.IsEmpty())
							_tiles->put_DiskCacheFilename(_bstr_t(m_Page5.m_editDbnameStr));

						if(!m_Page5.m_editBingKeyStr.IsEmpty() && (m_Page5.m_editBingKeyStr.CompareNoCase(m_pMapData->GetBingApiKey())== IDENTICAL_STRING))
							{
							m_pMapData->SetBingApiKey(m_Page5.m_editBingKeyStr);
							}
		#pragma endregion

    }
	if (m_bPage6)
	{
		CMapData::STYLES::ProjectionMismatch = m_Page6.m_ProjMisMatch;
		CMapData::STYLES::ProjectionAbsence = m_Page6.m_ProjAbs;

	}
	m_map->Redraw2((long)_MapWinGIS::tkRedrawType::RedrawSkipDataLayers);
}
void CMyPropertySheet::AddNamesFromEnum(CMapData* pMapData, int count, int nStart, CComboBox& box)
{

	for (int i = 0; i < count; i++)
	{
		void* pstr;
		pMapData->enumStringsMap.Lookup(WORD(i + nStart), pstr);
		CString str((char*)pstr);
		box.AddString(str);
	}

}
void CMyPropertySheet::AddItemsToComboEx(CMapData* pMapData, int count, int nStart, CComboBoxEx& box)
{
	
	COMBOBOXEXITEM     cbi = { 0 };
		int                nItem;
		cbi.mask = CBEIF_IMAGE | /*CBEIF_OVERLAY |CBEIF_SELECTEDIMAGE |*/ CBEIF_TEXT | CBEIF_LPARAM;

	for (int i = 0; i < count; i++)
	{

			void* pstr;
			pMapData->enumStringsMap.Lookup(WORD(i + nStart), pstr);
			LPWSTR str((LPWSTR)pstr);

		cbi.iItem = i;
		cbi.iImage = I_IMAGECALLBACK;/* i;*/
		cbi.iSelectedImage = I_IMAGECALLBACK;/* i;*/
		cbi.lParam = (BOOL)TRUE;
	//	cbi.iOverlay = count;
		cbi.lParam = (LPARAM)(BOOL)1;  // Assign custom data to item.
		cbi.pszText = str;  // The control will request the information by using
		nItem = box.InsertItem(&cbi);
//		ASSERT(nItem == 0);

											// the CBEN_GETDISPINFO notification codes.
	}
}
void CMyPropertySheet::AddItemsToLineCombo(CMapData* pMapData, int count, int nStart, CLineComboBox& box, bool isLineWidth)
{
	for (int i = 0; i < count; i++)
	{
		void* pstr;
		pMapData->enumStringsMap.Lookup(WORD(i + nStart), pstr);
		CString str((char*)pstr);
		box.AddString(str);
		box.m_isLineWidth = isLineWidth;
	}

}

int CMyPropertySheet::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CMFCPropertySheet::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  Add your specialized creation code here
	return 0;
}
