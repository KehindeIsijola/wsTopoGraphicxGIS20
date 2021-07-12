#include "stdafx.h"
#include "msflexgrid.h"
#include "tpms.h"
#include "tabularprocess.h"

CTabularProcess::CTabularProcess(void)
{
	m_direct = true;
}

CTabularProcess::~CTabularProcess(void)
{
}

// add an item to a CMSFlexGrid table
void CTabularProcess::AddItemToTable(CMSFlexGrid& table, CString& str, long newrow)
{
	// add an item to current table at newrow, default = 0
	VARIANT vtIndex;
	vtIndex.lVal = newrow;
	vtIndex.vt = VT_I4;
	table.AddItem(str, vtIndex);
}

// find the first row of an CMSFlexGrid  table
long CTabularProcess::FindFirstTableRow(CMSFlexGrid& table, long row, long col)
{
	long i;
	for(i = row; table.GetTextMatrix(i, col) != _T(""); i--)
		if(i == 0)
			return 1L;
	return i;
}

long CTabularProcess::AddRow(CMSFlexGrid &table, int r)
{
	long rs = table.GetRows();
	long cr = table.GetRow();
	if(cr == rs - 1)
		table.SetRows(rs = rs + r);
	return rs - 1;
}

void CTabularProcess::RedRow(CMSFlexGrid &table, long f)
{
	if(table.GetRows() > f)
		table.SetRows(table.GetRows() - 1);

}

void CTabularProcess::ClipRow(CMSFlexGrid& table, CString& str, long rs, long re)
{
	long fc, fr;
	fc = table.GetFixedCols();
	fr = table.GetFixedRows();
	table.SetFixedCols(0);
	table.SetFixedRows(0);
	if(rs == -1)
		rs = 0;
	if(re == -1)
		re = table.GetRows() - 1;

	table.SetRow(rs);
	table.SetCol(0);
	table.SetColSel(table.GetCols() - 1);
	table.SetRowSel(re);
	str = table.GetClip();
	table.SetFixedCols(fc);
	table.SetFixedRows(fr);
}
	
int CTabularProcess::CountPoint(CMSFlexGrid& table, int& nPoint, long& prow, int nGrowby)
{
	long r, c = table.GetCols();
	if(r = table.GetRow() < prow)
		return FALSE;
	for(long i = 0; i < c; i++)
	{
	  if((table.GetTextMatrix(r, i)).IsEmpty())
		  return FALSE;
	}
	prow = r;
	nPoint+=nGrowby;
	return TRUE;
}

void CTabularProcess::KeyPress(CMSFlexGrid& table, CString& str, int& key)
{
	switch (key)
	{
	case VK_BACK:// backspace
		{
			int nl = str.GetLength() - 1;
			str.Delete(nl,1);
			table.SetText(str);
		}
		break;
//	case VK_ENTER:
//	case VK_F10:
//		break;
//	case VK_F12:
//		break;
	default:
		{
		if (key >= 32)
		{

		   if(::GetKeyState(VK_CONTROL) & 0x8000)
			{
				return;// interprete somewhere
			}
			else
				str.AppendChar(key);
				table.SetText (str);
			}	
		}
	}
	
}


CString CTabularProcess::PredictWord(CMSFlexGrid& table, long fr/*, int direct*/)
{
	long rw = table.GetRow();
	long c = table.GetCol();
	CString str, s0, s1, s2;
	str = table.GetText();
	if(rw <= fr)
		return str;// don't predict for first row(s)

	if(!table.GetText().IsEmpty())
		return str;// cell not blank

    long r;
	for(r = table.GetRow() -1L; str.IsEmpty(); r--)// lookup previous strings
		str = table.GetTextMatrix(r, c);
	s2= str;
	str.Empty();
	for(r = r; str.IsEmpty(); r--)
		str = table.GetTextMatrix(r, c);
	s1= str;

	s1.TrimLeft();
	s2.TrimLeft();
	str.Empty();
	int length = __min(s1.GetLength(), s2.GetLength());
	if(length > 0)
	{
		s0.Empty();
		int d, i = 0;
		while( s2[i] == s1[i] )
			{
				if(!m_direct)
					if(isdigit(s2.GetAt(i)) && s2.Find(_T(".")) == -1)
						break;
				s0 +=s2[i];
				if(++i == length)
				break;
			}// repeated up to here!
	str = s0;
	if(m_direct)
		return str;// direct string to string prediction

	if(str.IsEmpty())
		return str;

	if((d = s0.GetLength()) < length)
		{
			s0.Empty();
//			char buffer[20];
			for(i = d; i < length; i++)
			{
				if(!isdigit(s2[i]))
				break;
				s0+=s2[i];
			}
			if(s2.Find(_T(".")) != -1)
			{// it is an or floating number ie digits althrough
				// advance number by 1
			str.Insert(d,s0);
			return str;
			}
			else if(i == length)
			{// it is an or floating number ie digits althrough
				// advance number by 1
			s0 = i2s(s2i(s0) + 1);
			str.Insert(d,s0);
			return str;
			}
			else// contains suffix containing non-digits
			{
			s0 = i2s(s2i(s0) + 1);
			str.Insert(d,s0);

			d = str.GetLength();
//			i = length - d;
			s0.Empty();
			for(i = d; i < length; i++)
				s0+=s2[i];
			str.Insert(d, s0);
			}
		}
	return str;
	}
	return str;
}


