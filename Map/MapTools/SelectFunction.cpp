#include "SelectFunction.h"
#include "../Components/IMap.h"
#include "../Drawing/MapDrawArgs.h"
#include "GeoMouseArgs.h"
#include "../Components/Map.h"

using namespace System;
using namespace System::Diagnostics;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Map
	{

		SelectFunction::SelectFunction(IMap ^inMap) : MapFunction(inMap)
		{
			_selectionPen = gcnew Pen(Color::Black);
			_selectionPen->DashStyle = System::Drawing::Drawing2D::DashStyle::Dash;
		}

		void SelectFunction::OnDraw(MapDrawArgs ^e)
		{
			if (_isDragging) // don't draw anything unless we need to draw a select rectangle
			{
				Rectangle ^r = Opp::RectangleFromPoints(_startPoint, _currentPoint);
				r->Width -= 1;
				r->Height -= 1;
				e->Graphics->DrawRectangle(Pens::White, r);
				e->Graphics->DrawRectangle(_selectionPen, r);
			}
			MapFunction::OnDraw(e);
		}

		void SelectFunction::OnMouseDown(GeoMouseArgs ^e)
		{

			if (e->Button == MouseButtons->Left)
			{
				_startPoint = e->Location;
				_geoStartPoint = e->GeographicLocation;
				_isDragging = true;
			}
			MapFunction::OnMouseDown(e);
		}

		void SelectFunction::OnMouseMove(GeoMouseArgs ^e)
		{
			int x = Math::Min(Math::Min(_startPoint->X, _currentPoint->X), e->X);
			int y = Math::Min(Math::Min(_startPoint->Y, _currentPoint->Y), e->Y);
			int mx = Math::Max(Math::Max(_startPoint->X, _currentPoint->X), e->X);
			int my = Math::Max(Math::Max(_startPoint->Y, _currentPoint->Y), e->Y);
			_currentPoint = e->Location;
			if (_isDragging)
			{
				Map->Invalidate(gcnew Rectangle(x, y, mx - x, my - y));
			}
			MapFunction::OnMouseMove(e);
		}

		void SelectFunction::OnMouseUp(GeoMouseArgs ^e)
		{
			if (_isDragging == false)
			{
				return;
			}
			_currentPoint = e->Location;
			_isDragging = false;
			//Map.Invalidate(); // Get rid of the selection box
			//Application.DoEvents();
			IEnvelope ^env = gcnew Envelope(_geoStartPoint->X, e->GeographicLocation->X, _geoStartPoint->Y, e->GeographicLocation->Y);
			IEnvelope ^tolerant = env;

			if (Math::Abs(_startPoint->X - e->X) < 8 && Math::Abs(_startPoint->Y - e->Y) < 8)
			{
				Coordinate ^c1 = e->Map->PixelToProj(gcnew System::Drawing::Point(e->X - 4, e->Y - 4));
				Coordinate ^c2 = e->Map->PixelToProj(gcnew System::Drawing::Point(e->X + 4, e->Y + 4));
				tolerant = gcnew Envelope(c1, c2);
			}


			HandleSelection(tolerant, env);

			e->Map->MapFrame->Initialize();
			MapFunction::OnMouseUp(e);
		}

		void SelectFunction::HandleSelection(IEnvelope ^tolerant, IEnvelope ^strict)
		{
			Stopwatch ^sw = gcnew Stopwatch();
			sw->Start();
			Keys ^key = Control::ModifierKeys;
			if ((((key & Keys->Shift) == Keys->Shift) == false) && (((key & Keys->Control) == Keys->Control) == false))
			{
				// If they are not pressing shift, then first clear the selection before adding new members to it.
				IEnvelope ^region;

				Map->ClearSelection(region);

			}

			if ((key & Keys->Control) == Keys->Control)
			{
				IEnvelope ^region;
				Map->InvertSelection(tolerant, strict, SelectionModes::Intersects, region);
			}
			else
			{
				IEnvelope ^region;

				Map->Select(tolerant, strict, SelectionModes::Intersects, region);

			}
			sw->Stop();
			Debug::WriteLine("Handle Selection: " + sw->ElapsedMilliseconds);
		}
	}
}
