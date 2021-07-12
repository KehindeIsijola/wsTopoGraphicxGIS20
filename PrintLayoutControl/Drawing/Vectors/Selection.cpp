using namespace System;

#include "Selection.h"
#include "IDrawingFilter.h"
#include "SelectionModes.h"
#include "IDrawnState.h"

using namespace System::Collections::Generic;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		Selection::Selection(IDrawingFilter ^inFilter) : FilterCollection(inFilter, FilterTypes::Selection)
		{
			Selected = true;
			UseSelection = true;
			UseCategory = false;
			UseVisibility = false;
			UseChunks = false;
			SelectionMode = SelectionModes::IntersectsExtent;
		}

		bool Selection::InvertSelection(IEnvelope ^region, [System::Runtime::InteropServices::Out] IEnvelope ^%affectedArea)
		{
			SuspendChanges();
			bool flipped = false;
			affectedArea = gcnew Envelope();



			IDictionary<IFeature^, IDrawnState^> ^states = Filter->DrawnStates;
			for each (KeyValuePair<IFeature^, IDrawnState^> ^kvp in states)
			{
				bool doFlip = false;
				IFeature ^f = kvp.Key;
				if (SelectionMode == SelectionModes::IntersectsExtent)
				{
					if (region->Intersects(f->Envelope))
					{
						kvp.Value->IsSelected = !kvp.Value->IsSelected;
						affectedArea->ExpandToInclude(f->Envelope);
					}
				}
				else if (SelectionMode == SelectionModes::ContainsExtent)
				{
					if (region->Contains(f->Envelope))
					{
						kvp.Value->IsSelected = !kvp.Value->IsSelected;
						affectedArea->ExpandToInclude(f->Envelope);
					}
				}
				IPolygon ^reg = region->ToPolygon();
				IGeometry ^geom = Geometry::FromBasicGeometry(f->BasicGeometry);
				switch (SelectionMode)
				{
					case SelectionModes::Contains:
						if (region->Intersects(f->Envelope))
						{
							if (reg->Contains(geom))
							{
								doFlip = true;
							}
						}
						break;
					case SelectionModes::CoveredBy:
						if (reg->CoveredBy(geom))
						{
							doFlip = true;
						}
						break;
					case SelectionModes::Covers:
						if (reg->Covers(geom))
						{
							doFlip = true;
						}
						break;
					case SelectionModes::Disjoint:
						if (reg->Disjoint(geom))
						{
							doFlip = true;
						}
						break;
					case SelectionModes::Intersects:
						if (region->Intersects(f->Envelope))
						{
							if (reg->Intersects(geom))
							{
								doFlip = true;
							}
						}
						break;
					case SelectionModes::Overlaps:
						if (reg->Overlaps(geom))
						{
							doFlip = true;
						}
						break;
					case SelectionModes::Touches:
						if (reg->Touches(geom))
						{
							doFlip = true;
						}
						break;
					case SelectionModes::Within:
						if (reg->Within(geom))
						{
							doFlip = true;
						}
						break;
				}
				if (doFlip)
				{
					flipped = true;
					kvp.Value->IsSelected = !kvp.Value->IsSelected;
					affectedArea->ExpandToInclude(f->Envelope);
				}
			}
			ResumeChanges();
			return flipped;
		}
	}
}
