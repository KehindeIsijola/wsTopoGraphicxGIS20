// CMyGraph.h

#if !defined(MYGRAPHH__9DB68B4D_3C7C_47E2_9F72_EEDA5D2CDBB0__INCLUDED_)
#define MYGRAPHH__9DB68B4D_3C7C_47E2_9F72_EEDA5D2CDBB0__INCLUDED_
#pragma once


/////////////////////////////////////////////////////////////////////////////
// CMyGraphSeries

class CMyGraphSeries : public CObject
{
	friend class CMyGraph;

// Construction.
public:
	CMyGraphSeries(const CString& sLabel = "");
	virtual ~CMyGraphSeries();

// Declared but not defined.
private:
	CMyGraphSeries(const CMyGraphSeries& rhs);
	CMyGraphSeries& operator=(const CMyGraphSeries& rhs);

// Operations.
public:
	void		SetLabel(const CString& sLabel);
	CString	GetLabel() const;
	void		SetData(int nGroup, int nValue);
	int		GetData(int nGroup) const;

// Implementation.
private:
	int		GetMaxDataValue() const;
	int		GetNonZeroElementCount() const;
	int		GetDataTotal() const;
	void		SetTipRegion(int nGroup, const CRect& rc);
	void		SetTipRegion(int nGroup, const CRgn* prgn);
	int		HitTest(const CPoint& pt) const;
	CString	GetTipText(int nGroup) const;

// Data.
private:
	CString			m_sLabel;										// Series label.
	CDWordArray		m_dwaValues;									// Values array.
	CObArray			m_oaRegions;									// Tooltip regions.
};


/////////////////////////////////////////////////////////////////////////////
// CMyGraph

class CMyGraph : public CStatic
{
// Enum.
public:
	enum GraphType		{ Bar, Line, Pie, Points };

// Construction.
public:
	CMyGraph(GraphType eGraphType = CMyGraph::Pie);
	virtual ~CMyGraph();

// Declared but not defined.
private:
	CMyGraph(const CMyGraph& rhs);
	CMyGraph& operator=(const CMyGraph& rhs);

// Operations.
public:
	void		AddSeries(CMyGraphSeries& rMyGraphSeries);
	void		SetXAxisLabel(const CString& sLabel);
	void		SetYAxisLabel(const CString& sLabel);
	int		AppendGroup(const CString& sLabel);
	void		SetLegend(int nGroup, const CString& sLabel);
	void		SetGraphType(GraphType eType);
	void		SetGraphTitle(const CString& sTitle);
	int		LookupLabel(const CString& sLabel) const;

// Implementation.
private:
	void		DrawGraph(CDC& dc);
	void		DrawTitle(CDC& dc);
	void		SetupAxes(CDC& dc);
	void		DrawAxes(CDC& dc) const;
	void		DrawLegend(CDC& dc);
	void		DrawSeriesBar(CDC& dc) const;
	void		DrawSeriesLine(CDC& dc) const;
	void		DrawSeriesPie(CDC& dc) const;
	void        DrawSeriesPoints(CDC& dc) const;

	int		GetMaxLegendLabelLength(CDC& dc) const;
	int		GetMaxSeriesSize() const;
	int		GetMaxNonZeroSeriesSize() const;
	int		GetMaxDataValue() const;
	int		GetNonZeroSeriesCount() const;

	CString	GetTipText() const;

	int		OnToolHitTest(CPoint point, TOOLINFO* pTI) const;

	CPoint	WedgeEndFromDegrees(int nDegrees, const CPoint& ptCenter,
					int nRadius) const;

	static UINT			SpinTheMessageLoop(bool bNoDrawing = false,
								bool bOnlyDrawing = false,
								UINT uiMsgAllowed = WM_NULL);

	static void			RGBtoHLS(COLORREF crRGB, WORD& wH, WORD& wL, WORD& wS);
	static COLORREF	HLStoRGB(WORD wH, WORD wL, WORD wS);
	static WORD			HueToRGB(WORD w1, WORD w2, WORD wH);

	// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMyGraph)
	protected:
	virtual void PreSubclassWindow();
	//}}AFX_VIRTUAL

// Generated message map functions
protected:
	//{{AFX_MSG(CMyGraph)
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	//}}AFX_MSG
	afx_msg BOOL OnNeedText(UINT uiId, NMHDR* pNMHDR, LRESULT* pResult);
	DECLARE_MESSAGE_MAP()

// Data.
private:
	int				m_nXAxisWidth;
	int				m_nYAxisHeight;
	CPoint			m_ptOrigin;
	CRect				m_rcGraph;
	CRect				m_rcLegend;
	CRect				m_rcTitle;
	CString			m_sXAxisLabel;
	CString			m_sYAxisLabel;
	CString			m_sTitle;
	CDWordArray		m_dwaColors;
	CStringArray	m_saLegendLabels;
	CObList			m_olMyGraphSeries;
	GraphType		m_eGraphType;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(MYGRAPHH__9DB68B4D_3C7C_47E2_9F72_EEDA5D2CDBB0__INCLUDED_)
