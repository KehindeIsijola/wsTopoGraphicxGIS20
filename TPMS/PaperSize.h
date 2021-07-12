#pragma once
#include "afxcoll.h"
class CPaperSize
{
public:
	CPaperSize(void);
	~CPaperSize(void);
private:
	CWordArray m_paperWidths;
	CWordArray m_paperLengths;
public:
	CSize GetPaperSize(double drgwidth, double drglength);
    int m_StandardSize;
};

