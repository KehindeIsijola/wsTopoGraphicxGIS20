#include "LayoutScaleBar.h"
#include "LayoutMap.h"
#include "../Components/LayoutControl.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Design;
using namespace System::Drawing::Text;
using namespace System::ComponentModel;
using namespace TopoGraphicxGIS::Forms;
namespace TopoGraphicxGIS
{
	namespace Layout
	{
		namespace Elements
		{

			LayoutMap ^LayoutScaleBar::Map::get()
			{
				return _layoutMap;
			}

			void LayoutScaleBar::Map::set(LayoutMap ^value)
			{
				_layoutMap = value;
				LayoutElement::UpdateThumbnail();
				LayoutElement::OnInvalidate();
			}

			System::Drawing::Font ^LayoutScaleBar::Font::get()
			{
				return _font;
			}

			void LayoutScaleBar::Font::set(System::Drawing::Font ^value)
			{
				_font = value;
				LayoutElement::UpdateThumbnail();
				LayoutElement::OnInvalidate();
			}

			Color LayoutScaleBar::Color::get()
			{
				return _color;
			}

			void LayoutScaleBar::Color::set(System::Drawing::Color value)
			{
				_color = value;
				LayoutElement::UpdateThumbnail();
				LayoutElement::OnInvalidate();
			}

			TextRenderingHint ^LayoutScaleBar::TextHint::get()
			{
				return _textHint;
			}

			void LayoutScaleBar::TextHint::set(TextRenderingHint ^value)
			{
				_textHint = value;
				LayoutElement::UpdateThumbnail();
				LayoutElement::OnInvalidate();
			}

			int LayoutScaleBar::NumberOfBreaks::get()
			{
				return _numBreaks;
			}

			void LayoutScaleBar::NumberOfBreaks::set(int value)
			{
				_numBreaks = value;
				LayoutElement::UpdateThumbnail();
				LayoutElement::OnInvalidate();
			}

			ScaleBarUnits LayoutScaleBar::Unit::get()
			{
				return _unit;
			}

			void LayoutScaleBar::Unit::set(ScaleBarUnits value)
			{
				_unit = value;
				LayoutElement::UpdateThumbnail();
				LayoutElement::OnInvalidate();
			}

			bool LayoutScaleBar::BreakBeforeZero::get()
			{
				return _breakBeforeZero;
			}

			void LayoutScaleBar::BreakBeforeZero::set(bool value)
			{
				_breakBeforeZero = value;
				LayoutElement::UpdateThumbnail();
				LayoutElement::OnInvalidate();
			}

			String ^LayoutScaleBar::UnitText::get()
			{
				return _unitText;
			}

			void LayoutScaleBar::UnitText::set(String ^value)
			{
				_unitText = value;
				LayoutElement::UpdateThumbnail();
				LayoutElement::OnInvalidate();
			}

			TopoGraphicxGIS::Layout::LayoutControl ^LayoutScaleBar::LayoutControl::get()
			{
				return _layoutControl;
			}

			void LayoutScaleBar::LayoutControl::set(TopoGraphicxGIS::Layout::LayoutControl ^value)
			{
				_layoutControl = value;
				_layoutControl->ElementsChanged += gcnew System::EventHandler(this, &LayoutScaleBar::LayoutControlElementsChanged);
			}

			void LayoutScaleBar::LayoutControlElementsChanged(Object ^sender, EventArgs ^e)
			{
				if (_layoutControl->LayoutElements->Contains(_layoutMap) == false)
				{
					Map = nullptr;
				}
			}

			LayoutScaleBar::LayoutScaleBar()
			{
				Name = "Scale Bar";
				_font = gcnew System::Drawing::Font("Arial", 10);
				_color = System::Drawing::Color::Black;
				_unit = ScaleBarUnits::Kilometers;
				_unitText = "km";
				_numBreaks = 4;
				_textHint = TextRenderingHint::AntiAliasGridFit;
				ResizeStyle = Layout::ResizeStyle::HandledInternally;
			}

			void LayoutScaleBar::Draw(Graphics ^g, bool printing)
			{
				if (_layoutMap == nullptr || _layoutMap->Scale == 0)
				{
					return;
				}

				//Sets up the pens and brushes
				Brush ^scaleBrush = gcnew SolidBrush(_color);
				Pen ^scalePen = gcnew Pen(scaleBrush);

				//Calculates the width of one break in greographic units
				float unitLegnth = g->MeasureString(_unitText, _font)->Width * 2;
				float widthNoUnit = (Size->Width - unitLegnth);
				Int64 geoBreakWidth = Convert::ToInt64((widthNoUnit / 100 * _layoutMap->Scale) / GetConversionFactor(_unit.ToString()) / (_numBreaks));

				//If the geobreakWidth is less than 1 we return and don't draw anything
				if (geoBreakWidth < 1)
				{
					return;
				}

				//Save the old transform
				System::Drawing::Drawing2D::Matrix ^oldTransform = g->Transform;
				g->TranslateTransform(Location->X, Location->Y);
				TextRenderingHint oldHint = g->TextRenderingHint;
				g->TextRenderingHint = _textHint;

				double n = Math::Pow(10, geoBreakWidth.ToString()->Length - 1);
				geoBreakWidth = Convert::ToInt64(Math::Floor(geoBreakWidth / n) * n);
				Int64 breakWidth = Convert::ToInt64((1 * geoBreakWidth / _layoutMap->Scale) * GetConversionFactor(_unit.ToString()) * 100);
				float fontHeight = g->MeasureString(geoBreakWidth.ToString(), _font)->Height;
				float leftStart = g->MeasureString(Math::Abs(geoBreakWidth).ToString(), _font)->Width / 2.0F;

				//Decides if a break should be drawn before the zero
				int startBreak = 0;
				if (_breakBeforeZero)
				{
					startBreak = -1;
				}

				g->DrawLine(scalePen, leftStart, fontHeight * 1.6f, leftStart + (breakWidth * _numBreaks), fontHeight * 1.6f);

				g->DrawString("1 : " + String::Format("{0:0,0}", Map->Scale), _font, scaleBrush, leftStart - (g->MeasureString(Math::Abs(geoBreakWidth * startBreak).ToString(), _font)->Width / 2), fontHeight * 2.5F);

				for (int i = startBreak; i <= _numBreaks + startBreak; i++)
				{
					g->DrawLine(scalePen, leftStart, fontHeight * 1.1f, leftStart, fontHeight + (fontHeight * 1.1f));
					g->DrawString(Math::Abs(geoBreakWidth * i).ToString(), _font, scaleBrush, leftStart - (g->MeasureString(Math::Abs(geoBreakWidth * i).ToString(), _font)->Width / 2), 0);
					leftStart = leftStart + breakWidth;
				}
				g->DrawString(_unitText, _font, scaleBrush, leftStart - breakWidth + (fontHeight / 2), fontHeight * 1.1f);

				//Restore the old transform
				g->Transform = oldTransform;
				g->TextRenderingHint = oldHint;

			}

			double LayoutScaleBar::GetConversionFactor(String ^mapWinUnits)
			{
//C# TO C++ CONVERTER NOTE: The following 'switch' operated on a string variable and was converted to C++ 'if-else' logic:
//				switch (mapWinUnits.ToLower())
//ORIGINAL LINE: case "lat/long":
				if (mapWinUnits->ToLower() == "lat/long")
				{
						return (4366141.73);
				}
//ORIGINAL LINE: case "meters":
				else if (mapWinUnits->ToLower() == "meters")
				{
						return (39.3700787);
				}
//ORIGINAL LINE: case "centimeters":
				else if (mapWinUnits->ToLower() == "centimeters")
				{
						return (0.393700787);
				}
//ORIGINAL LINE: case "feet":
				else if (mapWinUnits->ToLower() == "feet")
				{
						return (12);
				}
//ORIGINAL LINE: case "inches":
				else if (mapWinUnits->ToLower() == "inches")
				{
						return (1);
				}
//ORIGINAL LINE: case "kilometers":
				else if (mapWinUnits->ToLower() == "kilometers")
				{
						return (39370.0787);
				}
//ORIGINAL LINE: case "miles":
				else if (mapWinUnits->ToLower() == "miles")
				{
						return (63360);
				}
//ORIGINAL LINE: case "millimeters":
				else if (mapWinUnits->ToLower() == "millimeters")
				{
						return (0.0393700787);
				}
//ORIGINAL LINE: case "yards":
				else if (mapWinUnits->ToLower() == "yards")
				{
						return (36);
				}
				else
				{
						return (0);
				}
			}
		}
	}
}
