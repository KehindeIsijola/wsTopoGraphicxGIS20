// InputReader.h: interface for the InputReader class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_INPUTREADER_H__5975EFD1_AEFB_4A37_AF24_80EB0E8894D3__INCLUDED_)
#define AFX_INPUTREADER_H__5975EFD1_AEFB_4A37_AF24_80EB0E8894D3__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <string>
#include <vector>
#include "Interpolater.h"
#include "ContourConrec.h"
#include "tpms\point3d.h"

using namespace std;

class InputReader  
{
public:
	InputReader() throw() {}
	InputReader(string filename, int NDPR) throw() { Read(filename, NDPR); }
	void Read(string filename, int NDPR=3) throw();
	void ReadIn(CString filename) throw();
	void ReadCSV(string filename, int& epsg) throw();
	int ReadRaster(CString filename) throw();
	const vector<Point3D>& Get3DPoints() const throw() { return m_vecPoints; }
	const vector<CPoint3d>& GetCPoint3ds() const throw() { return m_vecCPoint3ds; }
	void Dump(ostream& os) const throw();
	int GetCols();
	int GetRows();
	float GetMaxZ();
	float  GetMinZ();
	float GetMaxX();
	float  GetMinX();
	float GetMaxY();
	float  GetMinY();
	int GetBytes();
	int GetStartBytes();
	int m_NDPR;
private:
	float m_zMax, m_zMin;
	float m_xMax, m_xMin;
	float m_yMax, m_yMin;
	int m_rows;
	int m_cols;
	int m_lineLength;
	int m_firstlineLength;
	vector<Point3D> m_vecPoints;
	vector<CPoint3d> m_vecCPoint3ds;
//	CRaster* m_Raster;
};

#endif // !defined(AFX_INPUTREADER_H__5975EFD1_AEFB_4A37_AF24_80EB0E8894D3__INCLUDED_)
