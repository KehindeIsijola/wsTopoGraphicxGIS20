#include "LineDecoration.h"
#include "../../Points/IPointSymbolizer.h"
#include "../../Points/PointSymbolizer.h"
#include "../../Points/Symbols/PointTypes.h"
#include "../../../Size2D.h"
#include "../../../RandomEM.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Serialization;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		LineDecoration::LineDecoration()
		{
			_symbol = gcnew PointSymbolizer(Global::RandomColor(), PointShapes::Triangle, 10);
			_flipAll = false;
			_flipFirst = true;
			_rotateWithLine = true;
			_numSymbols = 2;
		}

		void LineDecoration::Draw(Graphics ^g, GraphicsPath ^path, double scaleWidth)
		{
			if (NumSymbols == 0)
			{
				return;
			}
			GraphicsPathIterator ^myIterator = gcnew GraphicsPathIterator(path);
			myIterator->Rewind();
			int start, end;
			bool isClosed;
			Size2D ^symbolSize = _symbol->GetSize();
			Bitmap ^symbol = gcnew Bitmap(safe_cast<int>(symbolSize->Width), safe_cast<int>(symbolSize->Height));
			Graphics ^sg = Graphics::FromImage(symbol);
			_symbol->Draw(sg, gcnew Rectangle(0, 0, safe_cast<int>(symbolSize->Width), safe_cast<int>(symbolSize->Height)));
			delete sg;


			Matrix ^oldMat = g->Transform;
			array<PointF^> ^points;
			if (path->PointCount == 0)
			{
				return;
			}
			try
			{
				points = path->PathPoints;
			}
			catch (...)
			{
				return;
			}
			PointF ^offset;

			int count = 0;
			while (myIterator->NextSubpath(start, end, isClosed) > 0)
			{
				count = count + 1;
				// First marker
				PointF ^startPoint = points[start];
				PointF ^stopPoint = points[start + 1];
				float angle = 0.0F;
				if (_rotateWithLine)
				{
					angle = GetAngle(startPoint, stopPoint);
				}
				if (FlipFirst && !FlipAll)
				{
					FlipAngle(angle);
				}
				offset = GetOffset(startPoint, stopPoint);
				startPoint = gcnew PointF(startPoint->X + offset->X, startPoint->Y + offset->Y);
				Matrix ^rotated = g->Transform;
				rotated->RotateAt(angle, startPoint);
				g->Transform = rotated;
				DrawImage(g, startPoint, symbol);
				g->Transform = oldMat;

				// Second marker
				if (NumSymbols > 1)
				{
					angle = 0.0F;
					if (_rotateWithLine)
					{
						angle = GetAngle(points[end - 1], points[end]);
					}
					if (FlipAll)
					{
						FlipAngle(angle);
					}
					offset = GetOffset(points[end - 1], points[end]);
					PointF ^endPoint = gcnew PointF(points[end]->X + offset->X, points[end]->Y + offset->Y);
					rotated = g->Transform;
					rotated->RotateAt(angle, endPoint);
					g->Transform = rotated;
					DrawImage(g, endPoint, symbol);
					g->Transform = oldMat;
				}
				if (NumSymbols > 2)
				{
					double totalLength = GetLength(points, start, end);
					double span = totalLength / (NumSymbols - 1);
					for (int i = 1; i < NumSymbols - 1; i++)
					{
						DecorationSpot spot = GetPosition(points, span * i, start, end);
						angle = 0.0F;
						if (_rotateWithLine)
						{
							angle = GetAngle(spot.Before, spot.After);
						}
						offset = GetOffset(spot.Before, spot.After);
						PointF ^location = gcnew PointF(spot.Position->X + offset->X, spot.Position->Y + offset->Y);
						if (FlipAll)
						{
							FlipAngle(angle);
						}
						rotated = g->Transform;
						rotated->RotateAt(angle, location);
						g->Transform = rotated;
						DrawImage(g, location, symbol);
						g->Transform = oldMat;
					}
				}
			}

		}

		PointF ^LineDecoration::GetOffset(PointF ^point, PointF ^nextPoint)
		{
			double dx = nextPoint->X - safe_cast<double>(point->X);
			double dy = nextPoint->Y - safe_cast<double>(point->Y);
			double len = Math::Sqrt(dx * dx + dy * dy);
			dx = dx / len;
			dy = dy / len;
			if (dx * dy < 0)
			{
				// Quadrants 1 or 2
				return gcnew PointF(safe_cast<float>(_offset * dy), safe_cast<float>(_offset * dx));
			}
			return gcnew PointF(safe_cast<float>(-_offset * dy), safe_cast<float>(-_offset * dx));
		}

		LineDecoration::DecorationSpot LineDecoration::GetPosition(array<PointF^> ^points, double pathLength, int start, int end)
		{
			double lenSqr = 0;
			double pathLenSqr = pathLength * pathLength;
			DecorationSpot result = DecorationSpot();
			for (int i = start; i < end; i++)
			{
				double dx = points[i + 1]->X - points[i]->X;
				double dy = points[i + 1]->Y - points[i]->Y;
				lenSqr += dx * dx + dy * dy;
				if (pathLenSqr >= lenSqr)
				{
					continue;
				}
				double segLen = Math::Sqrt(dx * dx + dy * dy);
				double backLen = Math::Sqrt(lenSqr) - Math::Sqrt(pathLenSqr);
				double rat = backLen / segLen;
				float x = safe_cast<float>(points[i + 1]->X - rat * dx);
				float y = safe_cast<float>(points[i + 1]->Y - rat * dy);

				result.Position = gcnew PointF(x, y);
				result.Before = points[i];
				result.After = points[i + 1];
				return result;
			}
			return result;
		}

		double LineDecoration::GetLength(array<PointF^> ^points, int start, int end)
		{
			double lenSqr = 0;
			for (int i = start; i < end; i++)
			{
				double dx = points[i + 1]->X - points[i]->X;
				double dy = points[i + 1]->Y - points[i]->Y;
				lenSqr += dx * dx + dy * dy;
			}
			return Math::Sqrt(lenSqr);
		}

		void LineDecoration::DrawImage(Graphics ^g, PointF ^center, Image ^image)
		{

			PointF ^topLeft = center;
			topLeft->X -= safe_cast<float>(image->Width) / 2;
			topLeft->Y -= safe_cast<float>(image->Height) / 2;
			g->DrawImage(image, topLeft);
		}

		void LineDecoration::FlipAngle(float %angle)
		{
			angle = angle + 180;
			if (angle > 360)
			{
				angle -= 360;
			}
		}

		float LineDecoration::GetAngle(PointF ^start, PointF ^end)
		{

			double dx = end->X - start->X;
			double dy = end->Y - start->Y;
			if (dx == 0 || dy == 0)
			{
				return 0;
			}
			double angle = Math::Atan(dy / dx);
			return safe_cast<float>(angle * 360 / Math::PI);
		}

		IPointSymbolizer ^LineDecoration::Symbol::get()
		{
			return _symbol;
		}

		void LineDecoration::Symbol::set(IPointSymbolizer ^value)
		{
			_symbol = value;
		}

		bool LineDecoration::FlipFirst::get()
		{
			return _flipFirst;
		}

		void LineDecoration::FlipFirst::set(bool value)
		{
			_flipFirst = value;
		}

		bool LineDecoration::FlipAll::get()
		{
			return _flipAll;
		}

		void LineDecoration::FlipAll::set(bool value)
		{
			_flipAll = value;
		}

		bool LineDecoration::RotateWithLine::get()
		{
			return _rotateWithLine;
		}

		void LineDecoration::RotateWithLine::set(bool value)
		{
			_rotateWithLine = value;
		}

		int LineDecoration::NumSymbols::get()
		{
			return _numSymbols;
		}

		void LineDecoration::NumSymbols::set(int value)
		{
			_numSymbols = value;
		}

		double LineDecoration::Offset::get()
		{
			return _offset;
		}

		void LineDecoration::Offset::set(double value)
		{
			_offset = value;
		}

		void LineDecoration::OnRandomize(Random ^generator)
		{
			Descriptor::OnRandomize(generator);
			// _symbol is randomizable so the base method already will have randomized this class
			_flipAll = TopoGraphicxGIS::Drawing::RandomEM::NextBool(generator);
			_flipFirst = TopoGraphicxGIS::Drawing::RandomEM::NextBool(generator);
			_rotateWithLine = TopoGraphicxGIS::Drawing::RandomEM::NextBool(generator);
			_numSymbols = generator->Next(0, 10);
			_offset = generator->NextDouble() * 10;
		}
	}
}
