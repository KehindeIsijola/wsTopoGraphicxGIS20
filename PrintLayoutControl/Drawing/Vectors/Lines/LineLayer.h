#pragma once

using namespace System;

#include "../FeatureLayer.h"
#include "ILineLayer.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class ILayer; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IProj; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class ILineSymbolizer; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class ILineScheme; } }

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

		public ref class LineLayer : FeatureLayer, ILineLayer
		{



			#pragma region Constructors

			/// <summary>
			/// Constructor
			/// </summary>
			/// <param name="inFeatureSet"></param>
			/// <exception cref="LineFeatureTypeException">Thrown if a non-line featureSet is supplied</exception>
		public:
			LineLayer(IFeatureSet ^inFeatureSet);

			/// <summary>
			/// Constructor that also shows progress
			/// </summary>
			/// <param name="inFeatureSet">A featureset that contains lines</param>
			/// <param name="progressHandler">An IProgressHandler for receiving status messages</param>
			/// <exception cref="LineFeatureTypeException">Thrown if a non-line featureSet is supplied</exception>
			LineLayer(IFeatureSet ^inFeatureSet, IProgressHandler ^progressHandler);

			/// <summary>
			/// Constructor that also shows progress
			/// </summary>
			/// <param name="inFeatureSet">A featureset that contains lines</param>
			/// <param name="progressHandler">An IProgressHandler for receiving status messages</param>
			/// <param name="container">An IContainer that the line layer should be created in</param>
			/// <exception cref="LineFeatureTypeException">Thrown if a non-line featureSet is supplied</exception>
			LineLayer(IFeatureSet ^inFeatureSet, ICollection<ILayer^> ^container, IProgressHandler ^progressHandler);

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


			/// <summary>
			/// Draws a LineString.
			/// </summary>
			/// <param name="g"></param>
			/// <param name="p"></param>
			/// <param name="pens"></param>
			/// <param name="bls"></param>
		internal:
			static void DrawLineString(Graphics ^g, IProj ^p, List<Pen^> ^pens, IBasicLineString ^bls);





			#pragma endregion



			#pragma region Properties





			/// <summary>
			/// Gets or sets the line symbolizer to use for the selection
			/// </summary>
		public:
			[Category("Appearance"), Description("Gets or sets the set of characteristics that describe the selected features on this line layer."), TypeConverter(GeneralTypeConverter::typeid), Editor(LineSymbolizerEditor::typeid, UITypeEditor::typeid), ShallowCopy]
			property ILineSymbolizer ^SelectionSymbolizer
			{
				virtual ILineSymbolizer ^get() sealed new;
				virtual void set(ILineSymbolizer ^value) sealed new;
			}

			/// <summary>
			/// Gets or sets the FeatureSymbolizerOld determining the shared properties.  This is actually still the PointSymbolizerOld
			/// and should not be used directly on Polygons or Lines.
			/// </summary>
			/// <exception cref="System.InvalidOperationException">Unable to assign a non-point symbolizer to a PointLayer</exception>
			[Category("Appearance"), Description("Gets or sets the set of characteristics that describe the un-selected features on this line layer."), TypeConverter(GeneralTypeConverter::typeid), Editor(LineSymbolizerEditor::typeid, UITypeEditor::typeid), ShallowCopy]
			property ILineSymbolizer ^Symbolizer
			{
				virtual ILineSymbolizer ^get() sealed new;
				virtual void set(ILineSymbolizer ^value) sealed new;
			}

			/// <summary>
			/// Gets or sets the line scheme subdividing the layer into categories.
			/// </summary>
			[Category("Appearance"), Description("Gets or sets the line scheme subdividing the layer into categories."), TypeConverter(GeneralTypeConverter::typeid), Editor(LineSchemePropertyGridEditor::typeid, UITypeEditor::typeid), Serialize("Symbology")]
			property ILineScheme ^Symbology
			{
				virtual ILineScheme ^get() sealed new;
				virtual void set(ILineScheme ^value) sealed new;
			}





			#pragma endregion


			#pragma region Protected Methods




			#pragma endregion


			#pragma region Private Functions






			#pragma endregion
		};
	}
}
