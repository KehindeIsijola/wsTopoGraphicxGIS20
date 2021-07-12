#pragma once

#include <string>
#include <vector>
#include <any>
#include <typeinfo>

//********************************************************************************************************
//The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
//you may not use this file except in compliance with the License. You may obtain a copy of the License at 
//http://www.mozilla.org/MPL/ 
//Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
//ANY KIND, either express or implied. See the License for the specificlanguage governing rights and 
//limitations under the License. 
//
//The Original Code is MapWindow Open Source. 
//
//The Initial Developer of this version of the Original Code is Daniel P. Ames using portions created by 
//Utah State University and the Idaho National Engineering and Environmental Lab that were released as 
//public domain in March 2004.  
//
//Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

class globals
{
	//public static MapWinGIS.Map map = null;
	//public static LegendControl.Legend Legend = null;
public:
	static std::wstring LastError;

private:
	class POINTAPI
	{
	public:
		int x = 0;
		int y = 0;
	};

//C# TO C++ CONVERTER NOTE: The following .NET DllImport attribute was converted using the Microsoft-specific __declspec(dllimport):
//[System::Runtime::InteropServices::DllImport("user32.dll")]
private:
	__declspec(dllimport) static void GetCursorPos(POINTAPI &lpPoint);

public:
	static Point GetCursorLocation();

	static bool IsSupportedPicture(std::any picture);

	static Color UintToColor(unsigned int val);

	static void GetRGB(int Color, int &r, int &g, int &b);

	static int ColorToInt(Color c);

//	public static Color HSLtoColor(float Hue, float Sat, float Lum)
//	{
//		//Note: Hue,Sat, Lum are values 0 - 1
//		int r = 0 ,g = 0,b = 0;
//		if( Sat == 0)
//		{
//			r = g = b = (int)(255 * Lum);
//			return Color.FromArgb(r,g,b);
//		}
//
//		float temp1,temp2, rTemp, gTemp, bTemp;
//
//		if(Lum < .5)
//		{
//			temp2=(float)(Lum*(1.0+Sat));
//		}
//		else
//		{
//			temp2=Lum+Sat - Lum*Sat;
//		}
//
//		temp1 = (float)(2.0*Lum - temp2);
//
//		rTemp = Hue+1f/3f;
//		gTemp = Hue;
//		bTemp = Hue - 1f/3f;
//
//		if(rTemp < 0)
//			rTemp += 1;
//		if(gTemp < 0)
//			gTemp += 1;
//		if(bTemp < 0)
//			bTemp += 1;
//
//		//calculate the Red Component
//		if (6.0*rTemp < 1)
//			r = (int)((temp1+(temp2-temp1)*6.0*rTemp) * 255);
//        else if (2.0*rTemp < 1)
//			r = (int)(temp2*255);
//        else //if (3.0*rTemp < 2)
//			r = (int)((temp1+(temp2-temp1)*((2.0/3.0)-rTemp)*6.0)*255);
//
//		//calculate the Green Component
//		if (6.0*gTemp < 1)
//			g = (int)((temp1+(temp2-temp1)*6.0*gTemp) * 255);
//		else if (2.0*gTemp < 1)
//			g = (int)(temp2*255);
//		else //if (3.0*gTemp < 2)
//			g = (int)((temp1+(temp2-temp1)*((2.0/3.0)-gTemp)*6.0)*255);
//
//		//calculate the Blue Component
//		if (6.0*bTemp < 1)
//			b = (int)((temp1+(temp2-temp1)*6.0*bTemp) * 255);
//		else if (2.0*bTemp < 1)
//			b = (int)(temp2*255);
//		else //if (3.0*bTemp < 2)
//			b = (int)((temp1+(temp2-temp1)*((2.0/3.0)-bTemp)*6.0)*255);
//
//        return Color.FromArgb(r,g,b);

//	}

	static Color HSLtoColor(float Hue, float Sat, float Lum);



	static void GetHSL(Color c, float &Hue, float &Sat, float &Lum);



};
class Constants
{
public:
	static int ITEM_HEIGHT;
	static int ITEM_PAD;
	static int ITEM_RIGHT_PAD;
	//  TEXT
	static int TEXT_HEIGHT;
	static int TEXT_TOP_PAD;
	static int TEXT_LEFT_PAD;
	static int TEXT_RIGHT_PAD;
	static int TEXT_RIGHT_PAD_NO_ICON;
	//  CHECK BOX
	static int CHECK_TOP_PAD;
	static int CHECK_LEFT_PAD;
	static int CHECK_BOX_SIZE;
	//  EXPANSION BOX
	static int EXPAND_BOX_TOP_PAD;
	static int EXPAND_BOX_LEFT_PAD;
	static int EXPAND_BOX_SIZE;
	//  GROUP
	static int GRP_INDENT;
	//	LIST ITEMS
	static int LIST_ITEM_INDENT;
	static int ICON_RIGHT_PAD;
	static int ICON_TOP_PAD;
	static int ICON_SIZE;

	//	CONNECTION LINES FROM GROUPS TO SUB ITEMS
	static int VERT_LINE_INDENT;
	static int VERT_LINE_GRP_TOP_OFFSET;
	//	COLOR SCHEME CONSTANTS
	static int CS_ITEM_HEIGHT;
	static int CS_TOP_PAD;
	static int CS_PATCH_WIDTH;
	static int CS_PATCH_HEIGHT;
	static int CS_PATCH_LEFT_INDENT;
	static int CS_TEXT_LEFT_INDENT;
	static int CS_TEXT_TOP_PAD;
	//	SCROLLBAR
	static int SCROLL_WIDTH;
	//	MISC
	// DROP_TOLERANCE 4

	static int INVALID_INDEX;

	// constants for the new symbology
	static int ICON_WIDTH;
	static int ICON_HEIGHT;

	//*******************************************************
	//Visual Basic Related constants
	//*******************************************************
	static int VB_SHIFT_BUTTON;
	static int VB_LEFT_BUTTON;
	static int VB_RIGHT_BUTTON;


};
