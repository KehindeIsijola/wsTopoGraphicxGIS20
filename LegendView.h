
#pragma once

#include "ViewTree.h"
#include "CCVersatileTreeCtrl.h"
#include "CDMap.h"
#include "LayerObject.h"

#define TVN_SELECTION_CHANGED		WM_USER+300
#define TVN_STATEICON_CLICKED		WM_USER+301
#define TVN_ITEM_CHECK_TOGGLE		WM_USER+302

typedef struct __PROJECTMEMBER
{
	__PROJECTMEMBER()
	{
		m_pCustomData = NULL;
	}
	~__PROJECTMEMBER();

	//Name of the project member
	CString  m_sName;

	//Custom data associated with the  member
	PCUSTOMITEMDATA		m_pCustomData;

}PROJECTMEMBER, *PPROJECTMEMBER;

//************************************************

typedef struct __PROJECTLEAD
{
	__PROJECTLEAD()
	{
		m_projMembers = NULL;
		m_pCustomData = NULL;
	}
	~__PROJECTLEAD();

	//Name of the lead
	CString m_sName;

	//Number of Project members under the lead
	int		m_nProjmembers;

	//Custom data associated with the lead
	PCUSTOMITEMDATA		m_pCustomData;

	//Project members under the lead
	PPROJECTMEMBER	m_projMembers;

}PROJECTLEAD, *PPROJECTLEAD;

//************************************************
typedef struct __PROJECT
{
	__PROJECT()
	{
		m_projLead = NULL;
		m_pCustomData = NULL;
	}
	~__PROJECT();


	CString m_sTitle;
	int     m_nProjLeads;
	PPROJECTLEAD  m_projLead;
	PCUSTOMITEMDATA		m_pCustomData;

}PROJECT, *PPROJECT;


class CLegendViewToolBar : public CMFCToolBar
{
	virtual void OnUpdateCmdUI(CFrameWnd* /*pTarget*/, BOOL bDisableIfNoHndler)
	{
		CMFCToolBar::OnUpdateCmdUI((CFrameWnd*) GetOwner(), bDisableIfNoHndler);
	}

	virtual BOOL AllowShowOnList() const { return FALSE; }
};

class CLegendView : public CDockablePane
{
// Construction
public:
	CLegendView();

	void AdjustLayout();
	void OnChangeVisualStyle();
    long GetSelectedLayer();
// Attributes
	void FillLegendView(IShapefilePtr sf = NULL,  int LayerHandle = 0);
	CViewTree m_wndLegendTreeView;
protected:
	HTREEITEM m_hRoot;
	CDMap* _map;
	CImageList m_LegendViewImages;
	CImageList m_LegendImages;
	CImageList  m_Stateimagelist;
	CImageList  *m_pimagelist;
	void InitializeTree();
	CLegendViewToolBar m_wndToolBar;
	int ChangeImageColor(int nImage, COLORREF color);
	void SetBitMapColor(CBitmap& bmp, COLORREF color, COLORREF excludeColor);


	HICON m_hIcon;

	BOOL        m_bDragging;
	HTREEITEM   m_hitemDrag;
	HTREEITEM   m_hitemDrop;
	bool        m_addFields;
	bool	    m_bAllowExpand;


// Implementation
public:
	virtual ~CLegendView();
	// Attributes

protected:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);
	afx_msg void OnPaint();
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	afx_msg LRESULT OnAddTreLayerItem(WPARAM wParam, LPARAM lParam);
	afx_msg void OnEndLabelEdit(LPNMHDR pnmhdr, LRESULT *pLResult);
	afx_msg void OnBeginDrag(LPNMHDR pnmhdr, LRESULT *pLResult);
	afx_msg void OnItemChanged(LPNMHDR pnmhdr, LRESULT *pLResult);
	afx_msg void OnItemExpanding(LPNMHDR pnmhdr, LRESULT *pLResult);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnDestroy();
	void CheckSiblings(BOOL bCheck, HTREEITEM hItem);
	afx_msg void OnClickTree1(NMHDR* pNMHDR, LRESULT* pResult);

	BOOL    TransferItem(HTREEITEM hitem, HTREEITEM hNewParent);
	void    OnButtonUp(void);
	BOOL    IsChildNodeOf(HTREEITEM hitemChild, HTREEITEM hitemSuspectedParent);

	DECLARE_MESSAGE_MAP()
	virtual BOOL OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult);
public:
	afx_msg void OnZoomLayer();
	afx_msg void OnLegopSavelayerStyle();
	afx_msg void OnLegopLoadlayerstyle();
	afx_msg void OnLegopOpenfilelocation();
	afx_msg void OnMapobjectRemlayer();
	afx_msg void OnLegopProperties();

//	virtual void OnOK();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg LRESULT OnTreeSelectionChanged(WPARAM wparam, LPARAM lparam);
	afx_msg LRESULT OnTreeItemChecked(WPARAM wparam, LPARAM lparam);
//	afx_msg void OnBolditem();
//	afx_msg void OnNormalItem();
//	afx_msg void OnInsertAfter();
//	afx_msg void OnInsertBefore();
//	afx_msg void OnChangeColor();
//	afx_msg void OnDelete();
//	afx_msg void OnAddChkBox();
//	afx_msg void OnRemoveChkBox();
//	afx_msg void OnDisable();
//	afx_msg void OnEnable();
//	afx_msg void OnInitMenuPopup(CMenu* pMenu, UINT nIndex, BOOL bSysMenu);
//	afx_msg void OnExpandTree();

	afx_msg void OnLegendoperationHidelayer();
	afx_msg void OnLegendoperationShowlayer();
};

