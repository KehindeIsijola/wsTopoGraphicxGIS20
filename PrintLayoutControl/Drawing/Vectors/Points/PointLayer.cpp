using namespace System;

#include "PointLayer.h"
#include "../../ILayer.h"
#include "PointFeatureTypeException.h"
#include "PointScheme.h"
#include "../../IProj.h"
#include "IPointSymbolizer.h"
#include "IPointScheme.h"
#include "../IFeatureLayer.h"

using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Drawing::Design;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Forms;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Serialization;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		PointLayer::PointLayer(IFeatureSet ^inFeatureSet) : PointLayer(inFeatureSet, nullptr)
		{
			// this simply handles the default case where no status messages are requested

		}

		PointLayer::PointLayer(IFeatureSet ^inFeatureSet, IProgressHandler ^progressHandler) : FeatureLayer(inFeatureSet, nullptr, progressHandler)
		{
			Configure(inFeatureSet);

		}

		PointLayer::PointLayer(IFeatureSet ^inFeatureSet, ICollection<ILayer^> ^container, IProgressHandler ^progressHandler) : FeatureLayer(inFeatureSet, container, progressHandler)
		{
			Configure(inFeatureSet);
		}

		void PointLayer::Configure(IFeatureSet ^inFeatureSet)
		{
			if (inFeatureSet->FeatureType != FeatureTypes::Point && inFeatureSet->FeatureType != FeatureTypes::MultiPoint)
			{
				throw gcnew PointFeatureTypeException();
			}
			if (inFeatureSet->Features->Count == 0)
			{
				Envelope = gcnew Envelope(gcnew Coordinate(-180, -90), gcnew Coordinate(-180, -90));
			}
			if (inFeatureSet->Features->Count == 1)
			{
				Envelope = inFeatureSet->Envelope.Copy();
				Envelope->ExpandBy(10);
			}
			Symbology = gcnew PointScheme();
		}

		void PointLayer::DrawSnapShot(Graphics ^g, IProj ^p)
		{
			//IFeatureList fList = this.DataSet.Features;
			//double dX = Symbolizer.GeographicSize.XSize / 2;
			//double dY = Symbolizer.GeographicSize.YSize / 2;
			//Rectangle r = p.ImageRectangle;
			//if (Symbolizer.ScaleMode != ScaleModes.Geographic)
			//{
			//    System.Drawing.Point center = new System.Drawing.Point(r.Left + r.Width / 2, r.Top + r.Height / 2);
			//    int offsetX = Convert.ToInt32(center.X + Symbolizer.SymbolSize.Width);
			//    int offsetY = Convert.ToInt32(center.Y + Symbolizer.SymbolSize.Height);
			//    System.Drawing.Point offset = new System.Drawing.Point(offsetX, offsetY);
			//    ICoordinate c = p.PixelToProj(center);
			//    ICoordinate cOffset = p.PixelToProj(offset);
			//    dX = (cOffset.X - c.X) / 2;
			//    dY = (cOffset.Y - c.Y) / 2;
			//}
			//Bitmap symbol = new Bitmap(Symbolizer.PixelSize.Width, Symbolizer.PixelSize.Height);
			//Rectangle symbolRect = new Rectangle(0, 0, Symbolizer.PixelSize.Width, Symbolizer.PixelSize.Height);
			//Graphics symbolG = Graphics.FromImage(symbol);
			//Symbolizer.Draw(symbolG, symbolRect);
			//symbolG.Dispose();
			//IEnvelope env = p.GeographicExtents.Copy();
			//env.ExpandBy(dX, dY); // expand the envelope so we don't accidentally crop off points just outside the envelope.
			//foreach (IFeature feature in fList)
			//{
			//    ICoordinate[] coords = feature.BasicGeometry.Coordinates;
			//    foreach (ICoordinate center in coords)
			//    {
			//        if (env.Contains(center) == false) continue; // don't try to draw points where no part falls in the image
			//        Envelope imageBounds = new Envelope(center.X - dX, center.X + dX, center.Y - dY, center.Y + dY);
			//        Rectangle imageRect = p.ProjToPixel(imageBounds);
			//        g.DrawImage(symbol, imageRect);
			//    }
			//}

		}

		IPointSymbolizer ^PointLayer::SelectionSymbolizer::get()
		{
			return dynamic_cast<IPointSymbolizer^>(FeatureLayer::SelectionSymbolizer);
		}

		void PointLayer::SelectionSymbolizer::set(IPointSymbolizer ^value)
		{
			FeatureLayer::SelectionSymbolizer = value;
		}

		IPointSymbolizer ^PointLayer::Symbolizer::get()
		{
			return dynamic_cast<IPointSymbolizer^>(FeatureLayer::Symbolizer);
		}

		void PointLayer::Symbolizer::set(IPointSymbolizer ^value)
		{
			FeatureLayer::Symbolizer = value;
		}

		IPointScheme ^PointLayer::Symbology::get()
		{
			return dynamic_cast<IPointScheme^>(FeatureLayer::Symbology);
		}

		void PointLayer::Symbology::set(IPointScheme ^value)
		{
			FeatureLayer::Symbology = value;
		}

		IPointLayer ^PointLayer::OpenFile(String ^filename, IProgressHandler ^progressHandler)
		{
			ILayer ^fl = Components->LayerManager.DefaultLayerManager.OpenLayer(filename, progressHandler);
			return dynamic_cast<PointLayer^>(fl);

		}

		IPointLayer ^PointLayer::OpenFile(String ^filename)
		{
			IFeatureLayer ^fl = Components->LayerManager.DefaultLayerManager.OpenVectorLayer(filename);
			return dynamic_cast<PointLayer^>(fl);

		}
	}
}
