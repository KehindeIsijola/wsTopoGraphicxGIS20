#include "ColorEM.h"

using namespace System;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		Color ^ColorEM::Lighter(Color ^self, float brightness)
		{
			float b = brightness + self->GetBrightness();
			if (b < 0.0F)
			{
				b = 0.0F;
			}
			if (b > 1.0F)
			{
				b = 1.0F;
			}
			return Color::FromArgb(self->A, Global::ColorFromHSL(self->GetHue(), self->GetSaturation(), b));
		}

		Color ^ColorEM::Darker(Color ^self, float brightness)
		{
			float b = self->GetBrightness() - brightness;
			if (b < 0.0F)
			{
				b = 0.0F;
			}
			if (b > 1.0F)
			{
				b = 1.0F;
			}
			return Color::FromArgb(self->A, Global::ColorFromHSL(self->GetHue(), self->GetSaturation(), b));
		}

		float ColorEM::GetOpacity(Color ^self)
		{
			return self->A / 255.0F;
		}

		Color ^ColorEM::ToTransparent(Color ^self, float opacity)
		{
			int a = Convert::ToInt32(opacity * 255);
			if (a > 255)
			{
				a = 255;
			}
			if (a < 0)
			{
				a = 0;
			}
			return Color::FromArgb(a, self);
		}

		Color ^ColorEM::ToOpaque(Color ^self)
		{
			return Color::FromArgb(255, self);
		}

		Color ^ColorEM::BlendWith(Color ^self, Color ^other)
		{
			int A = (self->A + other->A) / 2;
			int B = (self->B + other->B) / 2;
			int G = (self->G + other->G) / 2;
			int R = (self->R + other->R) / 2;
			return Color::FromArgb(A, R, G, B);
		}
	}
}
