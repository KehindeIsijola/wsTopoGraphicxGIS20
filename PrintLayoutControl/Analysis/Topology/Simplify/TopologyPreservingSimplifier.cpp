using namespace System;

#include "TopologyPreservingSimplifier.h"
#include "TaggedLinesSimplifier.h"
#include "TaggedLineString.h"

using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace MapWindow::Geometries;
using namespace MapWindow::Geometries::Utilities;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Simplify
			{

				IGeometry ^TopologyPreservingSimplifier::Simplify(IGeometry ^geom, double distanceTolerance)
				{
					TopologyPreservingSimplifier ^tss = gcnew TopologyPreservingSimplifier(geom);
					tss->DistanceTolerance = distanceTolerance;
					return tss->GetResultGeometry();
				}

				TopologyPreservingSimplifier::TopologyPreservingSimplifier(IGeometry ^inputGeom)
				{
					_inputGeom = inputGeom;
				}

				double TopologyPreservingSimplifier::DistanceTolerance::get()
				{
					return _lineSimplifier->DistanceTolerance;
				}

				void TopologyPreservingSimplifier::DistanceTolerance::set(double value)
				{
					_lineSimplifier->DistanceTolerance = value;
				}

				IGeometry ^TopologyPreservingSimplifier::GetResultGeometry()
				{
					_lineStringMap = gcnew Hashtable();
					_inputGeom->Apply(gcnew LineStringMapBuilderFilter(this));
					_lineSimplifier->Simplify(gcnew ArrayList(_lineStringMap->Values));
					IGeometry ^result = (gcnew LineStringTransformer(this))->Transform(_inputGeom);
					return result;
				}

				TopologyPreservingSimplifier::LineStringTransformer::LineStringTransformer(TopologyPreservingSimplifier ^container)
				{
					_container = container;
				}

				IList<Coordinate^> ^TopologyPreservingSimplifier::LineStringTransformer::TransformCoordinates(IList<Coordinate^> ^coords, IGeometry ^parent)
				{
					if (dynamic_cast<LineString^>(parent) != nullptr)
					{
						TaggedLineString ^taggedLine = safe_cast<TaggedLineString^>(_container->_lineStringMap[parent]);
						return taggedLine->ResultCoordinates;
					}
					// for anything else (e.g. points) just copy the coordinates
					return GeometryTransformer::TransformCoordinates(coords, parent);
				}

				TopologyPreservingSimplifier::LineStringMapBuilderFilter::LineStringMapBuilderFilter(TopologyPreservingSimplifier ^container)
				{
					_container = container;
				}

				void TopologyPreservingSimplifier::LineStringMapBuilderFilter::Filter(IGeometry ^geom)
				{
					if (dynamic_cast<LinearRing^>(geom) != nullptr)
					{
						TaggedLineString ^taggedLine = gcnew TaggedLineString(safe_cast<LineString^>(geom), 4);
						_container->_lineStringMap->Add(geom, taggedLine);
					}
					else if (dynamic_cast<LineString^>(geom) != nullptr)
					{
						TaggedLineString ^taggedLine = gcnew TaggedLineString(safe_cast<LineString^>(geom), 2);
						_container->_lineStringMap->Add(geom, taggedLine);
					}
				}
			}
		}
	}
}
