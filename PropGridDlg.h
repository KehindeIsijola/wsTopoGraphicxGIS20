// PropGridDlg.h : header file
//

#pragma once
#include "TopoGraphicxGIS.h"
#include "PropertyGrid.h"
#include "GradientItem.h"
#include "SerialItem.h"
#include "RectItem.h"
#include "TreeItem.h"

// CPropGridDlg dialog
class CPropGridDlg : public CDialog
{
  // Construction
public:
  CPropGridDlg(CWnd* pParent = NULL);	// standard constructor

  // Dialog Data
  enum { IDD = IDD_PROPGRID_DIALOG };

protected:
  virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support

protected:
  CGradientItem m_item_gradient;
  CSerialItem m_item_serial;
  CRectItem m_item_rect;
  CTreeItem m_item_tree;

  // Implementation
protected:
  HICON m_hIcon;
  HITEM m_hItemLines;
  HITEM m_hItemShade;
  HITEM m_hItemGutter;
  HITEM m_hItemFocusDis;
#pragma region AutoCAD Settings
  HITEM m_hItemBorderGap;
  HITEM m_hItemPlanNo;
  HITEM m_hItemSurName;
  HITEM m_hItemTitleOfSurvey;
  HITEM m_hItemLocality;
  HITEM m_hItemLGA;
  HITEM m_hItemState;
  HITEM m_hItemDateOfSurvey;
  HITEM m_hItemScale;
  HITEM m_hItemdbTextSize;
  HITEM m_hItembeaconIdTextSize;
  HITEM m_hItemcoordTextSize;
  HITEM m_hItemPlanNoTextSize;
  HITEM m_hItemSurNameTextSize;
  HITEM m_hItemDateTextSize;
  HITEM m_hItemTitleTextSize;
  HITEM m_hItemTitleBuddyTextSize;
  HITEM m_hItemPointStyle;
  HITEM m_hItemOrientTextSize;
  HITEM m_hItemScaleTextSize;
  HITEM m_hItemBlockPlotTextSize;
  HITEM m_hItemGridIntervalY;
  HITEM m_hItemGridIntervalX;
  HITEM m_hItemShowArea;
  HITEM m_hItemAreaListingTextSize;
  HITEM m_hItemAreaTextSize;
  HITEM m_hItemOrPlanItemsTextSize;
  HITEM m_hItemRefPlanNo;
  HITEM m_hItemDesignation;
  HITEM m_hItemDistanceUnit;
  HITEM m_hItemCoordinatesOrigin;
  HITEM m_hItemSurveyorsAdd;
#pragma endregion

  // Generated message map functions
  virtual BOOL OnInitDialog();
  afx_msg void OnPaint();
  afx_msg HCURSOR OnQueryDragIcon();
  DECLARE_MESSAGE_MAP()

public:
  CPropertyGrid m_ctrlGrid;
  afx_msg LRESULT OnItemChanged(WPARAM, LPARAM);
  afx_msg void OnBnClickedOk();
  afx_msg void OnBnClickedCollapseAll();
  afx_msg void OnBnClickedExpandAll();
  afx_msg void OnBnClickedCustomColors();
  afx_msg void OnBnClickedCategorized();
  afx_msg void OnBnClickedAlphabetical();
  afx_msg void OnBnClickedNosort();
};
