#include "stdafx.h"
#include "PaperSize.h"


CPaperSize::CPaperSize(void)
{
	m_paperWidths.Add(26);// A10 width
	m_paperWidths.Add(37);// A9
	m_paperWidths.Add(52);// A8
	m_paperWidths.Add(74);// A7
	m_paperWidths.Add(105);// A6
	m_paperWidths.Add(148);// A5
	m_paperWidths.Add(210);// A4
	m_paperWidths.Add(297);// A3
	m_paperWidths.Add(420);// A2
	m_paperWidths.Add(594);// A1
	m_paperWidths.Add(841);// A0 width
	m_paperWidths.Add(1189);// A0L
	m_paperWidths.Add(1682);// A0XL

	m_paperLengths.Add(37);// A10 length
	m_paperLengths.Add(52);
	m_paperLengths.Add(74);
	m_paperLengths.Add(105);
	m_paperLengths.Add(148);
	m_paperLengths.Add(210);
	m_paperLengths.Add(297);
	m_paperLengths.Add(420);
	m_paperLengths.Add(594);
	m_paperLengths.Add(841);
	m_paperLengths.Add(1189);// A0 length
	m_paperLengths.Add(1682);
	m_paperLengths.Add(2378);
    m_StandardSize = 4;

}


CPaperSize::~CPaperSize(void)
{
}


CSize CPaperSize::GetPaperSize(double drgwidth, double drglength)
{// returns standard paper size, in appropriate orientation, suitable for the drawing in mm
	double inSize;// size of drawing (drglength * drgwidth)
	double outSize;// size of paper 
	int i;
	for(i = 0; i < m_paperLengths.GetCount(); i++)
	{
		outSize = (double)m_paperLengths[i] * (double)m_paperWidths[i];
		inSize = drglength * drgwidth;
		if(outSize > inSize)
			break;
	}
    m_StandardSize = i++;

//	double gapx = drgwidth < drglength ? ((double)m_paperWidths[i] - drgwidth)/2.0 : ((double)m_paperLengths[i] - drglength)/2.0;
//	double gapy = drglength > drgwidth ? ((double)m_paperLengths[i] - drglength)/2.0 : ((double)m_paperWidths[i] - drgwidth)/2.0;
//    if (i > 0)
//        i--;
	double gapx = drgwidth < drglength ? (double)m_paperWidths[i] : (double)m_paperLengths[i];
	double gapy = drglength > drgwidth ? (double)m_paperLengths[i] : (double)m_paperWidths[i];
	CSize paperSize(gapx, gapy);

	return paperSize;
}
