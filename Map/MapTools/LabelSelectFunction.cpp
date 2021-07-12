using namespace System;

#include "LabelSelectFunction.h"
#include "../Components/IMap.h"
#include "../Components/Map.h"
#include "../Drawing/MapDrawArgs.h"
#include "../Drawing/IMapLayer.h"
#include "../Drawing/MapFrame.h"
#include "../Drawing/Vectors/IMapFeatureLayer.h"
#include "../Drawing/Labels/IMapLabelLayer.h"
#include "GeoMouseArgs.h"

using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Map
	{

		LabelSelectFunction::LabelSelectFunction(IMap ^inMap) : MapFunction(inMap)
		{
			_selectionPen = gcnew Pen(Color::Black);
			_selectionPen->DashStyle = System::Drawing::Drawing2D::DashStyle::Dash;
			_doSelect = false;
			_selectTimer = gcnew Timer();
			_selectTimer->Interval = 10;
			_selectTimer->Tick += SelectTimerTick;
		}

		IEnvelope ^LabelSelectFunction::SelectionEnvelope::get()
		{
			return _selectionEnvelope;
		}

		void LabelSelectFunction::SelectTimerTick(Object ^sender, System::EventArgs ^e)
		{
			_selectTimer->Stop();
			Map->ResetBuffer();
		}

		void LabelSelectFunction::OnDraw(MapDrawArgs ^e)
		{
			if (_isDragging)
			{
				Rectangle ^r = Opp::RectangleFromPoints(_startPoint, _currentPoint);
				r->Width -= 1;
				r->Height -= 1;
				e->Graphics->DrawRectangle(Pens::White, r);
				e->Graphics->DrawRectangle(_selectionPen, r);
			}
			if (_doSelect)
			{

				for each (IMapLayer ^lyr in Map->MapFrame.Layers)
				{
					IMapFeatureLayer ^fl = dynamic_cast<IMapFeatureLayer^>(lyr);
					if (fl == nullptr)
					{
						continue;
					}
					IMapLabelLayer ^gll = fl->LabelLayer;
					//gll.Select(_selectionEnvelope, e); // using this form of selection can test the actual pixel rectangles
					if (gll != nullptr)
					{
						gll->Invalidate();
					}
				}
				_doSelect = false;
				_selectTimer->Start();

			}
			MapFunction::OnDraw(e);
		}

		void LabelSelectFunction::OnMouseDown(GeoMouseArgs ^e)
		{
			if (e->Button == MouseButtons->Left)
			{
				_startPoint = e->Location;
				_geoStartPoint = e->GeographicLocation;
				_isDragging = true;
			}
			MapFunction::OnMouseDown(e);
		}

		void LabelSelectFunction::OnMouseMove(GeoMouseArgs ^e)
		{
			_currentPoint = e->Location;
			Map->Invalidate();
			MapFunction::OnMouseMove(e);
		}

		void LabelSelectFunction::OnMouseUp(GeoMouseArgs ^e)
		{
			_currentPoint = e->Location;
			_isDragging = false;
			Map->Invalidate();
			if (_geoStartPoint != nullptr)
			{
				_selectionEnvelope = gcnew Envelope(_geoStartPoint->X, e->GeographicLocation->X, _geoStartPoint->Y, e->GeographicLocation->Y);
			}


			// If they are not pressing shift, then first clear the selection before adding new members to it.
			if (((Control::ModifierKeys & Keys->Shift) == Keys->Shift) == false)
			{
				for each (IMapLayer ^lyr in Map->MapFrame.Layers)
				{
					IMapFeatureLayer ^fl = dynamic_cast<IMapFeatureLayer^>(lyr);
					if (fl == nullptr)
					{
						continue;
					}
					IMapLabelLayer ^gll = fl->LabelLayer;
					if (gll != nullptr)
					{
						gll->ClearSelection();
					}
				}

			}

			_doSelect = true;
			e->Map->MapFrame->ResetBuffer();
			e->Map->Invalidate();
			MapFunction::OnMouseUp(e);
		}
	}
}
