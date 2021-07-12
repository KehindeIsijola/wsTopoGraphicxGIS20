#pragma once

#ifdef TPMS_IMPL
   #define CLASS_DECL_TPMS   __declspec(dllexport)
#else
   #define CLASS_DECL_TPMS   __declspec(dllimport)
#endif

class CMSFlexGrid;

class  CLASS_DECL_TPMS CTabularProcess
{
public:
	CString PredictWord(CMSFlexGrid& table, long fr = 1/*, int direct = 1*/);
	void ClipRow(CMSFlexGrid& table, CString& str, long rs, long re);// row op
	void KeyPress(CMSFlexGrid& table, CString& str, int& key);// row op
	int CountPoint(CMSFlexGrid& table, int& nPoint, long& prow, int nGrowby = 1);// increase count, return previous
	long AddRow(CMSFlexGrid& table, int r = 1);// increase table rows
	void RedRow(CMSFlexGrid& table, long f = 1);// reduce table rows
	CTabularProcess(void);
	~CTabularProcess(void);
	// add an item to a CMSFlexGrid table
	void AddItemToTable(CMSFlexGrid& table, CString& str, long newrow = 0);
	// find the first row of an CMSFlexGrid  table
	long FindFirstTableRow(CMSFlexGrid& table, long row, long col);
	bool m_direct;
};

