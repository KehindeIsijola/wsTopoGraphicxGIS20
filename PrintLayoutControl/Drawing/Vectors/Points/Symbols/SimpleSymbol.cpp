#include "SimpleSymbol.h"
#include "../../../Size2D.h"
#include "SymbolTypes.h"
#include "../../../RandomEM.h"

using namespace System;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Xml::Serialization;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Serialization;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		SimpleSymbol::SimpleSymbol()
		{
			Configure();
		}

		SimpleSymbol::SimpleSymbol(Color ^color)
		{
			Configure();
			_color = color;
		}

		SimpleSymbol::SimpleSymbol(Color ^color, PointShapes shape)
		{
			Configure();
			_color = color;
			_pointShape = shape;
		}

		SimpleSymbol::SimpleSymbol(Color ^color, PointShapes shape, double size)
		{
			Configure();
			_color = color;
			_pointShape = shape;
			Size = gcnew Size2D(size, size);
		}

		void SimpleSymbol::Configure()
		{
			OutlinedSymbol::SymbolType = SymbolTypes::Simple;
			_color = Global::RandomColor();
			_pointShape = PointShapes::Rectangle;
		}

		Color ^SimpleSymbol::GetColor()
		{
			return _color;
		}

		void SimpleSymbol::SetColor(Color ^color)
		{
			_color = color;
		}

		void SimpleSymbol::OnDraw(Graphics ^g, double scaleSize)
		{
			if (scaleSize == 0)
			{
				return;
			}
			if (Size->Width == 0 || Size->Height == 0)
			{
				return;
			}
			SizeF ^size = gcnew SizeF(safe_cast<float>(scaleSize * Size->Width), safe_cast<float>(scaleSize * Size->Height));
			Brush ^fillBrush = gcnew SolidBrush(Color);
			float w = safe_cast<float>(OutlineWidth * scaleSize);
			Pen ^scalePen = gcnew Pen(OutlineColor, w);
			scalePen->Alignment = PenAlignment::Outset;
			GraphicsPath ^gp = gcnew GraphicsPath();
			switch (PointShape)
			{
				case PointShapes::Diamond:
					AddRegularPoly(gp, size, 4);
					break;
				case PointShapes::Ellipse:
					AddEllipse(gp, size);
					break;
				case PointShapes::Hexagon:
					AddRegularPoly(gp, size, 6);
					break;
				case PointShapes::Pentagon:
					AddRegularPoly(gp, size, 5);
					break;
				case PointShapes::Rectangle:
					gp->AddRectangle(gcnew RectangleF(-size->Width / 2, -size->Height / 2, size->Width, size->Height));
					break;
				case PointShapes::Star:
					AddStar(gp, size);
					break;
				case PointShapes::Triangle:
					AddRegularPoly(gp, size, 3);
					break;
			}
			g->FillPath(fillBrush, gp);
			OnDrawOutline(g, scaleSize, gp);
			delete gp;

		}

		Color ^SimpleSymbol::Color::get()
		{
			return _color;
		}

		void SimpleSymbol::Color::set(Color ^value)
		{
			_color = value;
		}

		String ^SimpleSymbol::XmlColor::get()
		{
			return ColorTranslator::ToHtml(_color);
		}

		void SimpleSymbol::XmlColor::set(String ^value)
		{
			_color = ColorTranslator::FromHtml(value);
		}

		float SimpleSymbol::Opacity::get()
		{
			return _color->A / 255.0F;
		}

		void SimpleSymbol::Opacity::set(float value)
		{
			int alpha = safe_cast<int>(value * 255);
			if (alpha > 255)
			{
				alpha = 255;
			}
			if (alpha < 0)
			{
				alpha = 0;
			}
			if (alpha != _color->A)
			{
				_color = Color->FromArgb(alpha, _color);
			}

		}

		PointShapes SimpleSymbol::PointShape::get()
		{
			return _pointShape;
		}

		void SimpleSymbol::PointShape::set(PointShapes value)
		{
			_pointShape = value;
		}

		void SimpleSymbol::OnRandomize(Random ^generator)
		{
			_color = TopoGraphicxGIS::Drawing::RandomEM::NextColor(generator);
			Opacity = TopoGraphicxGIS::Drawing::RandomEM::NextFloat(generator);
			_pointShape = TopoGraphicxGIS::Drawing::RandomEM::NextEnum<PointShapes>(generator);

			OutlinedSymbol::OnRandomize(generator);
		}

		void SimpleSymbol::AddStar(GraphicsPath ^gp, SizeF ^ScaledSize)
		{

			array<PointF^> ^PolyPoints = gcnew array<PointF^>(11);
			for (int I = 0; I <= 10; I++)
			{
				double ang = I * Math::PI / 5;

				float x = Convert::ToSingle(Math::Cos(ang)) * ScaledSize->Width / 2.0f;
				float y = Convert::ToSingle(Math::Sin(ang)) * ScaledSize->Height / 2.0f;
				if (I % 2 == 0)
				{
					x /= 2; // the shorter radius points of the star
					y /= 2;
				}
				PolyPoints[I] = gcnew PointF(x, y);
			}
			gp->AddPolygon(PolyPoints);
		}

		void SimpleSymbol::DrawStar(Graphics ^g, Pen ^ScaledBorderPen, Brush ^fillBrush, SizeF ^ScaledSize)
		{

			array<PointF^> ^PolyPoints = gcnew array<PointF^>(11);
			for (int I = 0; I <= 10; I++)
			{
				double ang = I * Math::PI / 5;

				float x = Convert::ToSingle(Math::Cos(ang)) * ScaledSize->Width / 2.0f;
				float y = Convert::ToSingle(Math::Sin(ang)) * ScaledSize->Height / 2.0f;
				if (I % 2 == 0)
				{
					x /= 2; // the shorter radius points of the star
					y /= 2;
				}
				PolyPoints[I] = gcnew PointF(x, y);
			}
			if (fillBrush != nullptr)
			{
				g->FillPolygon(fillBrush, PolyPoints, FillMode::Alternate);
			}
			if (ScaledBorderPen != nullptr)
			{
				g->DrawPolygon(ScaledBorderPen, PolyPoints);
			}

		}

		void SimpleSymbol::AddEllipse(GraphicsPath ^gp, SizeF ^ScaledSize)
		{
			PointF ^UpperLeft = gcnew PointF(-ScaledSize->Width / 2, -ScaledSize->Height / 2);
			RectangleF ^destRect = gcnew RectangleF(UpperLeft, ScaledSize);
			gp->AddEllipse(destRect);
		}

		void SimpleSymbol::DrawEllipse(Graphics ^g, Pen ^ScaledBorderPen, Brush ^fillBrush, SizeF ^ScaledSize)
		{
			PointF ^UpperLeft = gcnew PointF(-ScaledSize->Width / 2, -ScaledSize->Height / 2);
			RectangleF ^destRect = gcnew RectangleF(UpperLeft, ScaledSize);
			if (fillBrush != nullptr)
			{
				g->FillEllipse(fillBrush, destRect);
			}
			if (ScaledBorderPen != nullptr)
			{
				g->DrawEllipse(ScaledBorderPen, destRect);
			}
		}

		void SimpleSymbol::AddRegularPoly(GraphicsPath ^gp, SizeF ^ScaledSize, int NumSides)
		{
			array<PointF^> ^PolyPoints = gcnew array<PointF^>(NumSides + 1);

			// Instead of figuring out the points in cartesian, figure them out in angles and re-convert them.
			for (int I = 0; I <= NumSides; I++)
			{
				double ang = I * (2 * Math::PI) / NumSides;
				float x = Convert::ToSingle(Math::Cos(ang)) * ScaledSize->Width / 2.0f;
				float y = Convert::ToSingle(Math::Sin(ang)) * ScaledSize->Height / 2.0f;
				PolyPoints[I] = gcnew PointF(x, y);
			}
			gp->AddPolygon(PolyPoints);
		}

		void SimpleSymbol::DrawRegularPoly(Graphics ^g, Pen ^ScaledBorderPen, Brush ^fillBrush, SizeF ^ScaledSize, int NumSides)
		{
			array<PointF^> ^PolyPoints = gcnew array<PointF^>(NumSides + 1);

			// Instead of figuring out the points in cartesian, figure them out in angles and re-convert them.
			for (int I = 0; I <= NumSides; I++)
			{
				double ang = I * (2 * Math::PI) / NumSides;
				float x = Convert::ToSingle(Math::Cos(ang)) * ScaledSize->Width / 2.0f;
				float y = Convert::ToSingle(Math::Sin(ang)) * ScaledSize->Height / 2.0f;
				PolyPoints[I] = gcnew PointF(x, y);
			}
			if (fillBrush != nullptr)
			{
				g->FillPolygon(fillBrush, PolyPoints, FillMode::Alternate);
			}
			if (ScaledBorderPen != nullptr)
			{
				g->DrawPolygon(ScaledBorderPen, PolyPoints);
			}

		}
	}
}
