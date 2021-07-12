#pragma once

using namespace System;

#include "../FeatureLayer.h"
#include "IPolygonLayer.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class ILayer; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IProj; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IPolygonSymbolizer; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IPolygonScheme; } }

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The core libraries for the TopoGraphicxGIS 6.0 project.
//
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is TopoGraphicxGIS.dll for the TopoGraphicxGIS 6.0 project
//
// The Initial Developer of this Original Code is Ted Dunsford. Created in September, 2007.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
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
		/// <summary>
		/// A layer with drawing characteristics for LineStrings
		/// </summary>
		public ref class PolygonLayer : FeatureLayer, IPolygonLayer
		{



			#pragma region Constructors


			/// <summary>
			/// Constructor
			/// </summary>
			///<param name="inFeatureSet">A featureset that contains polygons</param>
			///<exception cref="PolygonFeatureTypeException">Thrown if a non-polygon featureset is supplied.</exception>
		public:
			PolygonLayer(IFeatureSet ^inFeatureSet);

			/// <summary>
			/// Constructor that also shows progress
			/// </summary>
			/// <param name="inFeatureSet">A featureset that contains polygons</param>
			/// <param name="progressHandler">An IProgressHandler to recieve progress messages</param>
			/// <exception cref="PolygonFeatureTypeException">Thrown if a non-polygon featureset is supplied.</exception>
			PolygonLayer(IFeatureSet ^inFeatureSet, IProgressHandler ^progressHandler);

			/// <summary>
			/// Constructor that also shows progress
			/// </summary>
			/// <param name="inFeatureSet">A featureset that contains polygons</param>
			/// <param name="progressHandler">An IProgressHandler to recieve progress messages</param>
			/// <param name="container">A Container to store the newly created layer in.</param>
			/// <exception cref="PolygonFeatureTypeException">Thrown if a non-polygon featureset is supplied.</exception>
			PolygonLayer(IFeatureSet ^inFeatureSet, ICollection<ILayer^> ^container, IProgressHandler ^progressHandler);

		private:
			void Configure(IFeatureSet ^inFeatureSet);


			#pragma endregion


			#pragma region Methods



			/// <summary>
			/// Draws some section of the extent to the specified graphics object.
			/// </summary>
			/// <param name="g">The graphics object to draw to.</param>
			/// <param name="p">The projection interface that specifies how to transform geographic coordinates to an image.</param>
		public:
			virtual void DrawSnapShot(Graphics ^g, IProj ^p) override;



			#pragma endregion







			#pragma region Properties

			/// <summary>
			/// Gets or sets the symbolic characteristics for the members of this symbol class that have been selected.
			/// </summary>
			[Category("Appearance"), Description("Gets or sets the symbolic characteristics for the regular polygons in this layer or symbol class"), TypeConverter(GeneralTypeConverter::typeid), Editor(PolygonSymbolizerEditor::typeid, UITypeEditor::typeid), ShallowCopy]
			property IPolygonSymbolizer ^SelectionSymbolizer
			{
				virtual IPolygonSymbolizer ^get() sealed new;
				virtual void set(IPolygonSymbolizer ^value) sealed new;
			}


			/// <summary>
			/// Gets or sets the default Polygon Symbolizer to use with all the lines on this layer.
			/// Setting this will not clear the existing individually specified Symbolizers,
			/// only the default symbolizer.
			/// </summary>
			[Category("Appearance"), Description("Gets or sets the symbolic characteristics for the regular "+ "polygons in this layer or symbol class"), TypeConverter(GeneralTypeConverter::typeid), Editor(PolygonSymbolizerEditor::typeid, UITypeEditor::typeid), ShallowCopy]
			property IPolygonSymbolizer ^Symbolizer
			{
				virtual IPolygonSymbolizer ^get() sealed new;
				virtual void set(IPolygonSymbolizer ^value) sealed new;
			}

			/// <summary>
			/// Gets or sets the polygon scheme that symbolically breaks down the drawing into symbol categories.
			/// </summary>
			[Category("Appearance"), Description("Gets or sets the entire scheme to use for symbolizing this polygon layer."), TypeConverter(GeneralTypeConverter::typeid), Editor(PolygonSchemePropertyGridEditor::typeid, UITypeEditor::typeid), Serialize("Symbology")]
			property IPolygonScheme ^Symbology
			{
				virtual IPolygonScheme ^get() sealed new;
				virtual void set(IPolygonScheme ^value) sealed new;
			}


			#pragma endregion




		};
	}
}
