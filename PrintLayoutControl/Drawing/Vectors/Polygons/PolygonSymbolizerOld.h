#pragma once

using namespace System;

#include "../FeatureSymbolizerOld.h"
#include "IPolygonSymbolizerOld.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class ILineSymbolizer; } }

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
// The Original Code is TopoGraphicxGIS.dll
//
// The Initial Developer of this Original Code is Ted Dunsford. Created in September, 2007.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace TopoGraphicxGIS::Geometries;
using namespace System::Drawing::Drawing2D;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{
		/// <summary>
		/// A class that specifically controls the drawing for Polygons
		/// </summary>
		public ref class PolygonSymbolizerOld : FeatureSymbolizerOld, IPolygonSymbolizerOld
		{
			#pragma region Variables


		private:
			ILineSymbolizer ^_borderSymbolizer;
			bool _borderIsVisible = false;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Constructor
			/// </summary>
		public:
			PolygonSymbolizerOld();

			/// <summary>
			/// Gets or sets the polygon symbolizer
			/// </summary>
			/// <param name="selected">Boolean, true if this should use a standard selection symbology of light cyan coloring</param>
			PolygonSymbolizerOld(bool selected);

			/// <summary>
			/// Creates a new polygon symbolizer based on the specified parameters.
			/// </summary>
			/// <param name="env">The IEnvelope representing the base geometric size of the layer.  This helps to estimate a useful geographic line width</param>
			/// <param name="selected">Boolean, true if this should use a standard selection symbology of light cyan coloring</param>
			PolygonSymbolizerOld(IEnvelope ^env, bool selected);

		private:
			void Configure();

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Replaces the drawing code so that the polygon characteristics are more evident.
			/// </summary>
			/// <param name="g"></param>
			/// <param name="target"></param>
		public:
			virtual void Draw(System::Drawing::Graphics ^g, System::Drawing::Rectangle ^target) override;



			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the border symbolizer
			/// </summary>
			property ILineSymbolizer ^BorderSymbolizer
			{
				virtual ILineSymbolizer ^get();
				virtual void set(ILineSymbolizer ^value);
			}

			/// <summary>
			/// Gets or sets a boolean that determines whether or not the polygon border should be drawn.
			/// </summary>
			property bool BorderIsVisible
			{
				virtual bool get();
				virtual void set(bool value);
			}



			#pragma endregion

		};
	}
}
