#pragma once

#include "../../../Descriptor.h"
#include "ISymbol.h"
#include "SymbolTypes.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class Size2D; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class Position2D; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class ISymbol; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/11/2009 10:05:42 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Xml::Serialization;
using namespace TopoGraphicxGIS::Serialization;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// A point symbolizer, is comprized of a set of symbols drawn one on top of the other.  This represents the base class
		/// for one of those symbols.  The specialized type, like CharacterSymbol, SimpleSymbol, and PictureSymbol.
		/// </summary>
		public ref class Symbol : Descriptor, ISymbol
		{

		private:
			static constexpr int TOP_LEFT = 0;
			static constexpr int TOP_RIGHT = 1;
			static constexpr int BOTTOM_LEFT = 2;
			static constexpr int BOTTOM_RIGHT = 3;

			#pragma region Private Variables

			double _angle = 0; // The angle in degrees
			Size2D ^_size;
			Position2D ^_offset;
			ISymbol ^_innerSymbol;
			SymbolTypes _symbolType = safe_cast<SymbolTypes>(0);


			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of Symbol
			/// </summary>
		public:
			Symbol();

			/// <summary>
			/// This creates a wrapper class encapsulates one of the available subclasses for
			/// symbol, enumerating the different options.
			/// </summary>
			/// <param name="type">The type to use for this symbol.</param>
			Symbol(SymbolTypes type);



			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Gets a color to represent this point.  If the point is using an image,
			/// then this color will be gray.
			/// </summary>
			/// <returns></returns>
			virtual Color ^GetColor();

			/// <summary>
			/// Sets the primary color of this symbol to the specified color if possible 
			/// </summary>
			/// <param name="color">The System.Drawing.Color to assign</param>
			virtual void SetColor(Color ^color);

			/// <summary>
			/// Only copies the shared placement aspects (Size, Offset, Angle) from the specified symbol.
			/// </summary>
			/// <param name="symbol">The symbol to copy values from.</param>
			virtual void CopyPlacement(ISymbol ^symbol) sealed;

			/// <summary>
			/// Draws this symbol to the graphics object given the symbolizer that specifies content
			/// across the entire set of scales.
			/// </summary>
			/// <param name="g">The graphics object should be adjusted so that (0,0) is the center of the symbol.</param>
			/// <param name="scaleWidth">If this should draw in pixels, this should be 1.  Otherwise, this should be
			/// the constant that you multiply against so that drawing using geographic units will draw in pixel units.</param>
			virtual void Draw(Graphics ^g, double scaleWidth) sealed;

			/// <summary>
			/// Calculates a size that would be necessary to contain the entire symbol, taking rotation and
			/// offset into account.
			/// </summary>
			/// <returns></returns>
			virtual Size2D ^GetBoundingSize() sealed;





			/// <summary>
			/// Multiplies all of the linear measurements found in this Symbol by the specified value.
			/// This is especially useful for changing units.
			/// </summary>
			/// <param name="value">The double precision floating point value to scale by.</param>
			virtual void Scale(double value) sealed;

			/// <summary>
			/// Modifies this symbol in a way that is appropriate for indicating a selected symbol.  
			/// This could mean drawing a cyan outline, or changing the color to cyan.
			/// </summary>
			virtual void Select();


			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the double precision floating point that controls the angle in degrees counter clockwise.
			/// </summary>
			[Serialize("Angle")]
			property double Angle
			{
				virtual double get() sealed;
				virtual void set(double value) sealed;
			}

			/// <summary>
			/// Gets or sets the 2D offset for this particular symbol
			/// </summary>
			[Serialize("Offset")]
			property Position2D ^Offset
			{
				virtual Position2D ^get() sealed;
				virtual void set(Position2D ^value) sealed;
			}

			/// <summary>
			/// Gets or sets the size
			/// </summary>
			[Serialize("Size")]
			property Size2D ^Size
			{
				virtual Size2D ^get() sealed;
				virtual void set(Size2D ^value) sealed;
			}

			/// <summary>
			/// Gets the symbol type for this symbol.
			/// </summary>
			[XmlIgnore]
			property SymbolTypes SymbolType
			{
				virtual SymbolTypes get();
			protected:
				virtual void set(SymbolTypes value);
			}




			#pragma endregion

			#pragma region Protected Methods

			///// <summary>
			///// Slightly modifies the copy process to duplicate an inner symbol if one is used.
			///// </summary>
			///// <param name="copy"></param>
			//protected override void OnCopy(Descriptor copy)
			//{
			//    Symbol s = copy as Symbol;
			//    if (s != null)
			//    {
			//        if (s._innerSymbol != null)
			//        {
			//            s._innerSymbol = s._innerSymbol.Copy();
			//        }
			//    }
			//    base.OnCopy(copy);
			//}

			/// <summary>
			/// Occurs during drawing.  The graphics object will already be rotated by the specified angle and 
			/// adjusted according to the specified offset.  The mask will also be drawn before the point.
			/// </summary>
			/// <param name="g"></param>
			/// <param name="scaleSize"></param>
		protected:
			virtual void OnDraw(Graphics ^g, double scaleSize);

			/// <summary>
			/// An overrideable implementation of randomizing the values for this class. 
			/// This can be useful for generating random symbols or else for unit testing.
			/// </summary>
			/// <param name="generator">The random number generator to use.</param>
			virtual void OnRandomize(Random ^generator) override;

			/// <summary>
			/// This occurs when the symbol is being instructed to scale.  The linear measurements are all 
			/// multiplied by the specified value.  This allows for additional behavior to be programmed,
			/// or the original behavior to be overridden or replaced.
			/// </summary>
			/// <param name="value">The double precision value to scale by.</param>
			virtual void OnScale(double value);

			#pragma endregion

			#pragma region Private Functions

		private:
			void SetInnerSymbol(SymbolTypes type);

			#pragma endregion



		};
	}
}
