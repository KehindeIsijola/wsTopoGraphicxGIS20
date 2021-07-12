using namespace System;

#include "LineLayer.h"
#include "../../ILayer.h"
#include "LineFeatureTypeException.h"
#include "LineScheme.h"
#include "../../IProj.h"
#include "ILineSymbolizer.h"
#include "ILineScheme.h"

using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Forms;
using namespace System::Drawing::Design;
using namespace TopoGraphicxGIS::Serialization;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		LineLayer::LineLayer(IFeatureSet ^inFeatureSet) : LineLayer(inFeatureSet, nullptr)
		{
		}

		LineLayer::LineLayer(IFeatureSet ^inFeatureSet, IProgressHandler ^progressHandler) : FeatureLayer(inFeatureSet, nullptr, progressHandler)
		{
			Configure(inFeatureSet);
		}

		LineLayer::LineLayer(IFeatureSet ^inFeatureSet, ICollection<ILayer^> ^container, IProgressHandler ^progressHandler) : FeatureLayer(inFeatureSet, container, progressHandler)
		{
			Configure(inFeatureSet);
		}

		void LineLayer::Configure(IFeatureSet ^inFeatureSet)
		{
			if (inFeatureSet->FeatureType != FeatureTypes::Line)
			{
				throw gcnew LineFeatureTypeException();
			}
			Symbology = gcnew LineScheme(Envelope);
		}

		void LineLayer::DrawSnapShot(Graphics ^g, IProj ^p)
		{
			// First pass is the "border" which actually fills things in, but then will be painted over with the fill.

			bool TO_DO_Draw_LINE_SNAPSHOT = true;
		}

		void LineLayer::DrawLineString(Graphics ^g, IProj ^p, List<Pen^> ^pens, IBasicLineString ^bls)
		{


			// Even if an entire multi-linestring is in view, entire parts may be outside the view
			if (bls->Envelope.Intersects(p->GeographicExtents) == false)
			{
				return;
			}

			// get the coordinates once and cache them, because some data types have to create the array.
			IList<Coordinate^> ^clist = bls->Coordinates;
			int count = clist->Count;
			array<System::Drawing::Point^> ^points = gcnew array<System::Drawing::Point^>(count);

			for (int i = 0; i < count; i++)
			{
				points[i] = p->ProjToPixel(clist[i]);
			}

			for each (Pen ^currentPen in pens)
			{
				g->DrawLines(currentPen, points);
			}



		}

		ILineSymbolizer ^LineLayer::SelectionSymbolizer::get()
		{
			return dynamic_cast<ILineSymbolizer^>(FeatureLayer::SelectionSymbolizer);
		}

		void LineLayer::SelectionSymbolizer::set(ILineSymbolizer ^value)
		{
			FeatureLayer::SelectionSymbolizer = value;
		}

		ILineSymbolizer ^LineLayer::Symbolizer::get()
		{
			return dynamic_cast<ILineSymbolizer^>(FeatureLayer::Symbolizer);
		}

		void LineLayer::Symbolizer::set(ILineSymbolizer ^value)
		{
			FeatureLayer::Symbolizer = value;
		}

		ILineScheme ^LineLayer::Symbology::get()
		{
			return dynamic_cast<ILineScheme^>(FeatureLayer::Symbology);
		}

		void LineLayer::Symbology::set(ILineScheme ^value)
		{
			FeatureLayer::Symbology = value;
		}
	}
}
