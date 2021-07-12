#include "globals.h"

std::wstring globals::LastError;

Point globals::GetCursorLocation()
{
	POINTAPI pnt = POINTAPI();
	GetCursorPos(pnt);
	return Point(pnt.x, pnt.y);
}

bool globals::IsSupportedPicture(std::any picture)
{
	if (picture == nullptr)
	{
		return true;
	}

	std::type_info picType = picture.type();
	if (Icon::typeid == picType)
	{
		return true;
	}
	if (Image::typeid == picType)
	{
		return true;
	}
	if (Bitmap::typeid == picType)
	{
		return true;
	}

	return false;
}

Color globals::UintToColor(unsigned int val)
{
	int r, g, b;

	GetRGB(static_cast<int>(val),r, g, b);

	return Color::FromArgb(255,r,g,b);
}

void globals::GetRGB(int Color, int &r, int &g, int &b)
{
	if (Color < 0)
	{
		Color = 0;
	}

	r = static_cast<int>(Color & 0xFF);
	g = static_cast<int>(Color & 0xFF00) / 256; //shift right 8 bits
	b = static_cast<int>(Color & 0xFF0000) / 65536; //shift right 16 bits
}

int globals::ColorToInt(Color c)
{
	int retval = (static_cast<int>(c.B)) << 16;
	retval += (static_cast<int>(c.G)) << 8;
	return retval + (static_cast<int>(c.R));
}

Color globals::HSLtoColor(float Hue, float Sat, float Lum)

{

	double r = 0, g = 0, b = 0;

	double temp1, temp2;



	if (Lum == 0)

	{

		r = g = b = 0;

	}

	else

	{

		if (Sat == 0)

		{

			r = g = b = Lum;

		}

		else

		{

			temp2 = ((Lum <= 0.5) ? Lum*(1.0 + Sat) : Lum + Sat - (Lum*Sat));

			temp1 = 2.0*Lum - temp2;



			std::vector<double> t3 = {Hue+1.0 / 3.0, Hue, Hue-1.0 / 3.0};

			std::vector<double> clr = {0, 0, 0};

			for (int i = 0;i < 3;i++)

			{

				if (t3[i] < 0)
				{

					t3[i] += 1.0;
				}

				if (t3[i] > 1)
				{

					t3[i] -= 1.0;
				}



				if (6.0*t3[i] < 1.0)
				{

					clr[i] = temp1 + (temp2 - temp1)*t3[i]*6.0;
				}

				else if (2.0*t3[i] < 1.0)
				{

					clr[i] = temp2;
				}

				else if (3.0*t3[i] < 2.0)
				{

					clr[i] = (temp1 + (temp2 - temp1)*((2.0 / 3.0) - t3[i])*6.0);
				}

				else
				{

					clr[i] = temp1;
				}

			}

			r = clr[0];

			g = clr[1];

			b = clr[2];

		}

	}
	return Color::FromArgb(static_cast<int>(255*r),static_cast<int>(255*g),static_cast<int>(255*b));
}

void globals::GetHSL(Color c, float &Hue, float &Sat, float &Lum)
{
	Hue = c.GetHue() / 360.0f;
	Sat = c.GetSaturation();
	Lum = c.GetBrightness();
}

int Constants::ITEM_HEIGHT = 18;
int Constants::ITEM_PAD = 4;
int Constants::ITEM_RIGHT_PAD = 5;
int Constants::TEXT_HEIGHT = 14;
int Constants::TEXT_TOP_PAD = 3;
int Constants::TEXT_LEFT_PAD = 30;
int Constants::TEXT_RIGHT_PAD = 25;
int Constants::TEXT_RIGHT_PAD_NO_ICON = 8;
int Constants::CHECK_TOP_PAD = 4;
int Constants::CHECK_LEFT_PAD = 15;
int Constants::CHECK_BOX_SIZE = 12;
int Constants::EXPAND_BOX_TOP_PAD = 5;
int Constants::EXPAND_BOX_LEFT_PAD = 3;
int Constants::EXPAND_BOX_SIZE = 8;
int Constants::GRP_INDENT = 3;
int Constants::LIST_ITEM_INDENT = 18;
int Constants::ICON_RIGHT_PAD = 25;
int Constants::ICON_TOP_PAD = 3;
int Constants::ICON_SIZE = 13;
int Constants::VERT_LINE_INDENT = (GRP_INDENT + 7);
int Constants::VERT_LINE_GRP_TOP_OFFSET = 14;
int Constants::CS_ITEM_HEIGHT = 14;
int Constants::CS_TOP_PAD = 1;
int Constants::CS_PATCH_WIDTH = 15;
int Constants::CS_PATCH_HEIGHT = 12;
int Constants::CS_PATCH_LEFT_INDENT = (CHECK_LEFT_PAD);
int Constants::CS_TEXT_LEFT_INDENT = (CS_PATCH_LEFT_INDENT + CS_PATCH_WIDTH + 3);
int Constants::CS_TEXT_TOP_PAD = 3;
int Constants::SCROLL_WIDTH = 15;
int Constants::INVALID_INDEX = -1;
int Constants::ICON_WIDTH = 24;
int Constants::ICON_HEIGHT = 13;
int Constants::VB_SHIFT_BUTTON = 1;
int Constants::VB_LEFT_BUTTON = 1;
int Constants::VB_RIGHT_BUTTON = 2;
