#pragma once

using namespace System;

#include "../FeatureLayer.h"
#include "IPointLayer.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class ILayer; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IProj; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IPointSymbolizer; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IPointScheme; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IPointLayer; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created in August, 2007.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
// Modified to do 3D in January 2008 by Ted Dunsford
//********************************************************************************************************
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

		/// <summary>
		/// This is a specialized FeatureLayer that specifically handles point drawing
		/// </summary>
		public ref class PointLayer : FeatureLayer, IPointLayer
		{



			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of a PointLayer without sending any status messages
			/// </summary>
			/// <param name="inFeatureSet">The IFeatureLayer of data values to turn into a graphical PointLayer</param>
			/// <exception cref="PointFeatureTypeException">Thrown if the featureSet FeatureType is not point or multi-point</exception>
		public:
			PointLayer(IFeatureSet ^inFeatureSet);

			/// <summary>
			/// Creates a new instance of a PointLayer for storing and drawing points
			/// </summary>
			/// <param name="inFeatureSet">Any implentation of an IFeatureLayer</param>
			/// <param name="progressHandler">A valid implementation of the IProgressHandler interface.</param>
			/// <exception cref="PointFeatureTypeException">Thrown if the featureSet FeatureType is not point or multi-point</exception>
			PointLayer(IFeatureSet ^inFeatureSet, IProgressHandler ^progressHandler);

			/// <summary>
			/// Creates a new instance of a PointLayer for storing and drawing points
			/// </summary>
			/// <param name="inFeatureSet">Any implentation of an IFeatureLayer</param>
			/// <param name="progressHandler">A valid implementation of the IProgressHandler interface.</param>
			/// <param name="container">An IContainer to contain this layer</param>
			/// <exception cref="PointFeatureTypeException">Thrown if the featureSet FeatureType is not point or multi-point</exception>
			PointLayer(IFeatureSet ^inFeatureSet, ICollection<ILayer^> ^container, IProgressHandler ^progressHandler);

		private:
			void Configure(IFeatureSet ^inFeatureSet);




			#pragma endregion

			#pragma region Methods




			/// <summary>
			/// Handles drawing point images to the graphics object.  The extent handling should be already figured out
			/// by using the projection interface.
			/// </summary>
			/// <param name="g">The Graphics object to draw to.</param>
			/// <param name="p">The projection tool that specifies how geographic coordinates should transform to visual coordinates.</param>
		public:
			virtual void DrawSnapShot(Graphics ^g, IProj ^p) override;


			#pragma endregion


			#pragma region Properties



			/// <summary>
			/// Gets or sets the pointSymbolizer characteristics to use for the selected features.
			/// </summary>
			[Category("Appearance"), Description("Gets or sets the symbolic characteristics to use for the selected features."), TypeConverter(GeneralTypeConverter::typeid), Editor(PointSymbolizerEditor::typeid, UITypeEditor::typeid), ShallowCopy]
			property IPointSymbolizer ^SelectionSymbolizer
			{
				virtual IPointSymbolizer ^get() sealed new;
				virtual void set(IPointSymbolizer ^value) sealed new;
			}



			/// <summary>
			/// Gets or sets the symbolic characteristics for this layer.
			/// </summary>
			[Category("Appearance"), Description("Gets or sets the symbolic characteristics for this layer."), TypeConverter(GeneralTypeConverter::typeid), Editor(PointSymbolizerEditor::typeid, UITypeEditor::typeid), ShallowCopy]
			property IPointSymbolizer ^Symbolizer
			{
				virtual IPointSymbolizer ^get() sealed new;
				virtual void set(IPointSymbolizer ^value) sealed new;
			}




			/// <summary>
			/// Gets the currently applied scheme.  Because setting the scheme requires a processor intensive
			/// method, we use the ApplyScheme method for assigning a new scheme.  This allows access
			/// to editing the members of an existing scheme directly, however.
			/// </summary>
			[Category("Appearance"), Description("Gets the currently applied scheme."), TypeConverter(GeneralTypeConverter::typeid), Editor(PointSchemePropertyGridEditor::typeid, UITypeEditor::typeid), Serialize("Symbology")]
			property IPointScheme ^Symbology
			{
				virtual IPointScheme ^get() sealed new;
				virtual void set(IPointScheme ^value) sealed new;
			}


			#pragma endregion



			#pragma region Static Methods

			/// <summary>
			/// Attempts to create a new PointLayer using the specified file.  If the filetype is not
			/// does not generate a point layer, an exception will be thrown.
			/// </summary>
			/// <param name="filename">A string filename to create a point layer for.</param>
			/// <param name="progressHandler">Any valid implementation of IProgressHandler for receiving progress messages</param>
			/// <returns>A PointLayer created from the specified filename.</returns>
			static IPointLayer ^OpenFile(String ^filename, IProgressHandler ^progressHandler);

			/// <summary>
			/// Attempts to create a new PointLayer using the specified file.  If the filetype is not
			/// does not generate a point layer, an exception will be thrown.
			/// </summary>
			/// <param name="filename">A string filename to create a point layer for.</param>
			/// <returns>A PointLayer created from the specified filename.</returns>
			static IPointLayer ^OpenFile(String ^filename);




			#pragma endregion

		};
	}
}
