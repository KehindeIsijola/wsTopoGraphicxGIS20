#pragma once

#include "IOutlinedSymbol.h"
#include "Symbol.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class IOutlinedSymbol; } }

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The basic module for TopoGraphicxGIS version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from TopoGraphicxGIS.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/13/2009 3:01:35 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace System::Drawing::Drawing2D;
using namespace System::Xml;
using namespace System::Xml::Serialization;
using namespace System::ComponentModel;
using namespace TopoGraphicxGIS::Serialization;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// OutlinedSymbol
		/// </summary>
		public ref class OutlinedSymbol : Symbol, IOutlinedSymbol
		{
			#pragma region Private Variables

		private:
			bool _useOutline = false;
			Color ^_outlineColor;
			double _outlineWidth = 0;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of OutlinedSymbol
			/// </summary>
		public:
			OutlinedSymbol();

			#pragma endregion

			#pragma region Methods



			/// <summary>
			/// Copies only the use outline, outline width and outline color properties from the specified symbol.
			/// </summary>
			/// <param name="symbol">The symbol to copy from.</param>
			virtual void CopyOutline(IOutlinedSymbol ^symbol) sealed;

			/// <summary>
			/// Handles the drawing code, extending it to include some outline content.
			/// </summary>
			/// <param name="g"></param>
			/// <param name="scaleSize"></param>
		protected:
			virtual void OnDraw(Graphics ^g, double scaleSize) override;

			/// <summary>
			/// Actually handles the rendering of the outline itself.  
			/// </summary>
			/// <param name="g"></param>
			/// <param name="scaleSize"></param>
			/// <param name="gp"></param>
			virtual void OnDrawOutline(Graphics ^g, double scaleSize, GraphicsPath ^gp);


			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the outline color that surrounds this specific symbol.
			/// (this will have the same shape as the symbol, but be larger.
			/// </summary>
		public:
			[XmlIgnore]
			property Color ^OutlineColor
			{
				virtual Color ^get() sealed;
				virtual void set(Color ^value) sealed;
			}

			/// <summary>
			/// Provided for XML serialization
			/// </summary>
			[XmlElement("OutlineColor"), Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			[Serialize("XmlOutlineColor")]
			property String ^XmlOutlineColor
			{
				String ^get();
				void set(String ^value);
			}

			/// <summary>
			/// This redefines the Alpha channel of the color to a floating point opacity
			/// that ranges from 0 to 1.
			/// </summary>
			[Serialize("OutlineOpacity")]
			property float OutlineOpacity
			{
				virtual float get() sealed;
				virtual void set(float value) sealed;
			}

			/// <summary>
			/// Gets or sets the size of the outline beyond the size of this symbol.
			/// </summary>
			[Serialize("OutlineWidth")]
			property double OutlineWidth
			{
				virtual double get() sealed;
				virtual void set(double value) sealed;
			}

			/// <summary>
			/// Gets or sets the boolean outline
			/// </summary>
			[Serialize("UseOutline")]
			property bool UseOutline
			{
				virtual bool get() sealed;
				virtual void set(bool value) sealed;
			}



			#pragma endregion

			#pragma region Protected Methods

			/// <summary>
			/// Occurs during the randomize process and allows future overriding of the process for sub-classes
			/// </summary>
			/// <param name="generator"></param>
		protected:
			virtual void OnRandomize(Random ^generator) override;

			#pragma endregion



		};
	}
}
