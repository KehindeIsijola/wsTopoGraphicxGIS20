// InputReader.cpp: implementation of the InputReader class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "ContourConrec.h"
#include "InputReader.h"
#include <fstream>
#include <sstream>
#include "tpms/CSVFile.h"//for tpms.dll
#include "tpms/tpms.h"
using namespace std;

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
int InputReader::ReadRaster(CString filename) throw()
{
	CCSVFile csvfile(filename, CCSVFile::modeRead);
	CStringArray sArray;
	float x, y, z;
	m_vecPoints.clear();

	while (csvfile.ReadData(sArray))
	{
		x = (float)s2d(sArray[0]);
		y = (float)s2d(sArray[1]);
		z = (float)s2d(sArray[2]);
		sArray.SetSize(0);
		m_vecPoints.push_back(Point3D(x, y, z));
	}
	return 0;
}
void InputReader::Read(string filename, int NDPR) throw()
{
	ifstream in(filename.c_str());
	if(!in) {
		::AfxMessageBox(_T("Failed to open..."));
		return;
	}
	float  b, d, x, y, z;
	char *pId = nullptr, *comments = nullptr, *tag = nullptr;
	m_vecPoints.clear();
	while(!in.eof()) {
		string line;
		getline(in, line);
		//if(line.find(";;"))
		istringstream iss(line);
		if (NDPR == 6)
		{
			iss >> pId >> b >> d >> x >> y >> z >> comments >> tag;
			if (pId == ";;")
				continue;

			m_vecCPoint3ds.push_back(CPoint3d(pId, x, y, z, comments, tag));

		}
		else
		{
			iss >> x >> y >> z;
			if (pId == ";;")
				continue;

			m_vecPoints.push_back(Point3D(x, y, z));
		}
	}
}

void InputReader::ReadCSV(string filename, int& epsg) throw()
{
	ifstream in(filename.c_str());
	if(!in) {
		::AfxMessageBox(_T("Failed to open..."));
		return;
	}
	float  lat, lon, z;
	string line;
	char *pId = nullptr, *comments = nullptr, *tag = nullptr;
	m_vecPoints.clear();
	getline(in, line);
	istringstream is0(line);
	is0 >> epsg;

	while(!in.eof()) {
		getline(in, line);
		istringstream iss(line);
		{
			iss >> pId >> lat >> lon >> z >> comments >> tag;

			if (pId == ";;")
				continue;
			m_vecCPoint3ds.push_back(CPoint3d(pId, lat, lon, z, comments, tag));

		}
	}
}

void InputReader::ReadIn(CString filename) throw()
{
	CCSVFile csvfile(filename, CCSVFile::modeRead);
	CStringArray sArray;
	float x, y, z;
	bool doOnce = true;
	bool fileHeader = true;

	m_vecPoints.clear();
	m_rows = m_cols = 0;
	float preX = 0.0;
	float preY = 0.0;
	float firstX = 0.0;
	float firstY = 0.0;
	m_firstlineLength = 0;
	m_lineLength = -1;
	m_zMax = m_zMin = 0.0;
	m_xMax = m_xMin = 0.0;
	m_yMax = m_yMin = 0.0;

	if (fileHeader)
	{
		csvfile.ReadData(sArray); // number of cols, rows
		m_rows = s2i(sArray[0]);
		m_cols = s2i(sArray[1]);
	}

	for (int i = 0; i < sArray.GetSize(); i++)
		m_firstlineLength += sArray[i].GetLength();
	sArray.SetSize(0);

	while(csvfile.ReadData(sArray))
	{ 	
		if (sArray[0] == ";;")
			continue;

		x = (float)s2d(sArray[0]);
		y = (float)s2d(sArray[1]);
		z = (float)s2d(sArray[2]);
		if (m_lineLength == -1)
		{
			m_lineLength = 0;
			for (int i = 0; i < sArray.GetSize(); i++)
				m_lineLength += sArray[i].GetLength();
		}

		if (!fileHeader)
		{
			if (preX != x)
			{
				m_rows++;
				preX = x;
				doOnce = false;
			}
			else if(preX == x)
				if(doOnce)m_cols++;
		}

		m_zMax = max(m_zMax, z);
		m_zMin = min(m_zMin, z);
		m_xMax = max(m_xMax, x);
		m_xMin = min(m_xMin, x);
		m_yMax = max(m_yMax, y);
		m_yMin = min(m_yMin, y);

		sArray.SetSize(0);
		m_vecPoints.push_back(Point3D(x, y, z));
	}
	csvfile.Close();
}

void InputReader::Dump(ostream& os) const throw()
{
	for(int i=0; i<(int)m_vecPoints.size(); i++)
		os << m_vecPoints[i].x << "\t" << m_vecPoints[i].y << "\t" << m_vecPoints[i].z << endl;
}
int InputReader::GetBytes()
{
	return m_lineLength;
}
int InputReader::GetStartBytes()
{
	return m_firstlineLength;
}
int InputReader::GetRows()
{
	return m_rows;
}
int InputReader::GetCols()
{
	return m_cols;
}
float  InputReader::GetMaxZ()
{
	return m_zMax;
}
float  InputReader::GetMinZ()
{
	return m_zMin;
}
float  InputReader::GetMaxX()
{
	return m_xMax;
}
float  InputReader::GetMinX()
{
	return m_xMin;
}
float  InputReader::GetMaxY()
{
	return m_yMax;
}
float  InputReader::GetMinY()
{
	return m_yMin;
}