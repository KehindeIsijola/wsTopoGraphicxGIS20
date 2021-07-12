using namespace System;

#include "PolygonLayer.h"
#include "../../ILayer.h"
#include "PolygonFeatureTypeException.h"
#include "PolygonScheme.h"
#include "../../IProj.h"
#include "IPolygonSymbolizer.h"
#include "IPolygonScheme.h"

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

		PolygonLayer::PolygonLayer(IFeatureSet ^inFeatureSet) : FeatureLayer(inFeatureSet)
		{
			Configure(inFeatureSet);
		}

		PolygonLayer::PolygonLayer(IFeatureSet ^inFeatureSet, IProgressHandler ^progressHandler) : FeatureLayer(inFeatureSet, nullptr, progressHandler)
		{
			Configure(inFeatureSet);
		}

		PolygonLayer::PolygonLayer(IFeatureSet ^inFeatureSet, ICollection<ILayer^> ^container, IProgressHandler ^progressHandler) : FeatureLayer(inFeatureSet, container, progressHandler)
		{
			Configure(inFeatureSet);
		}

		void PolygonLayer::Configure(IFeatureSet ^inFeatureSet)
		{
			if (inFeatureSet->FeatureType != FeatureTypes::Polygon)
			{
				throw gcnew PolygonFeatureTypeException();
			}
			PolygonScheme ^ps = gcnew PolygonScheme(Envelope);
			ps->SetParentItem(this);
			Symbology = ps;
			//ApplyScheme(Symbology);
		}

		void PolygonLayer::DrawSnapShot(Graphics ^g, IProj ^p)
		{
			bool To_DO_DRaw_Polygon_Snapshot = true;
		}

		IPolygonSymbolizer ^PolygonLayer::SelectionSymbolizer::get()
		{
			return dynamic_cast<IPolygonSymbolizer^>(FeatureLayer::SelectionSymbolizer);
		}

		void PolygonLayer::SelectionSymbolizer::set(IPolygonSymbolizer ^value)
		{
			FeatureLayer::SelectionSymbolizer = value;

		}

		IPolygonSymbolizer ^PolygonLayer::Symbolizer::get()
		{
			return dynamic_cast<IPolygonSymbolizer^>(FeatureLayer::Symbolizer);
		}

		void PolygonLayer::Symbolizer::set(IPolygonSymbolizer ^value)
		{
			FeatureLayer::Symbolizer = value;
		}

		IPolygonScheme ^PolygonLayer::Symbology::get()
		{
			return dynamic_cast<IPolygonScheme^>(FeatureLayer::Symbology);
		}

		void PolygonLayer::Symbology::set(IPolygonScheme ^value)
		{
			FeatureLayer::Symbology = value;
		}
	}
}
