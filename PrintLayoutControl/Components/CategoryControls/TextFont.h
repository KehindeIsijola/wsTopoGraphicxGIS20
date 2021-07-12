#pragma once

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 10/4/2009 11:37:04 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Serialization;

namespace TopoGraphicxGIS
{
	namespace Components
	{


		/// <summary>
		/// System.Font is notoriously difficult when serialization comes up.  This replaces that
		/// with a more serializable version.
		/// </summary>
		[Serializable]
		public ref class TextFont : IDisposable
		{
			#pragma region Private Variables

		private:
			String ^_familyName;
			float _size = 0;
			FontStyle ^_style;
			Color ^_color;
			StringAlignment ^_alignment;
			StringFormatFlags ^_flags;
			StringAlignment ^_lineAlignment;
			StringTrimming ^_trimming;

			Font ^_font;
			StringFormat ^_format;
			Brush ^_brush;

			bool _fontValid = false;
			bool _formatValid = false;
			bool _brushValid = false;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a default, black, 8pt sans serif font with a normal style.
			/// </summary>
		public:
			TextFont();

			/// <summary>
			/// Creates a sans serif, black, normal font of the specified size.
			/// </summary>
			/// <param name="size">The size to use.</param>
			TextFont(float size);


			/// <summary>
			/// Creates a new instance of TextFont
			/// </summary>
			TextFont(Font ^font, Color ^color);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="family"></param>
			/// <param name="size"></param>
			/// <param name="style"></param>
			/// <param name="color"></param>
			TextFont(FontFamily ^family, float size, FontStyle ^style, Color ^color);

		private:
			void Configure();



			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Assigns the parameters from the specifed StringFormat class to the members of
			/// this TextFont.
			/// </summary>
			/// <param name="format">The StringFormat to apply to this object</param>
		public:
			void SetFormat(StringFormat ^format);

			/// <summary>
			/// Sets the font on this Textfont to the specified value.
			/// </summary>
			/// <param name="font">The font to use.</param>
			void SetFont(Font ^font);

			/// <summary>
			/// This returns the actual internal font.  Be careful not to dispose this.  
			/// </summary>
			/// <returns>A System.Font</returns>
			Font ^GetFont();

			/// <summary>
			/// Draws the specified text to the specified graphics object in the specified location,
			/// but using all of the parameters specified by this TextFont object.
			/// </summary>
			/// <param name="g">The Graphics surface to draw to</param>
			/// <param name="text">The string text to draw</param>
			/// <param name="x">The x coordinate of the top left position</param>
			/// <param name="y">The y coordinate of the top left position</param>
			void Draw(Graphics ^g, String ^text, float x, float y);


			/// <summary>
			/// Draws the specified text to the specified graphics object in the specified location,
			/// but using all of the parameters specified by this TextFont object.
			/// </summary>
			/// <param name="g">The Graphics surface to draw to</param>
			/// <param name="text">The string text to draw</param>
			/// <param name="location">The System.Drawing.PointF describing the location to draw</param>
			void Draw(Graphics ^g, String ^text, PointF ^location);

			/// <summary>
			/// Handles drawing for point location drawing
			/// </summary>
			/// <param name="g">The System.Drawing.Graphics surface to draw to.</param>
			/// <param name="text">The string to draw</param>
			/// <param name="x">The x floating point value</param>
			/// <param name="y">The y floating point value</param>
		protected:
			virtual void OnDraw(Graphics ^g, String ^text, float x, float y);

			/// <summary>
			/// Handles drawing for drawing that falls within a rectangleF structure.
			/// </summary>
			/// <param name="g">The System.Drawing.Graphics surface to draw to</param>
			/// <param name="text">The string to draw</param>
			/// <param name="box">The System.Drawing.RectangleF structure</param>
			virtual void OnDraw(Graphics ^g, String ^text, RectangleF ^box);

		private:
			void Setup();


			/// <summary>
			/// Draws the specified text to the specified graphics object within the specified box.
			/// </summary>
			/// <param name="g">The graphics surface to draw to.</param>
			/// <param name="text">The text to draw</param>
			/// <param name="box">The rectangular box to draw within</param>
		public:
			void Draw(Graphics ^g, String ^text, RectangleF ^box);



			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the alignment information on the vertical plane
			/// </summary>
			[Serialize("Alignment")]
			property StringAlignment ^Alignment
			{
				StringAlignment ^get();
				void set(StringAlignment ^value);
			}

			/// <summary>
			/// Gets or sets the System.Color to use for the font color.
			/// </summary>
			[Serialize("Color")]
			property Color ^Color
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets the string family name for this font.
			/// </summary>
			[Serialize("FamilyName")]
			property String ^FamilyName
			{
				String ^get();
				void set(String ^value);
			}

			/// <summary>
			/// Gets or sets the string format flags
			/// </summary>
			[Serialize("FormatFlags")]
			property StringFormatFlags ^FormatFlags
			{
				StringFormatFlags ^get();
				void set(StringFormatFlags ^value);
			}

			/// <summary>
			/// Gets or sets the line alignment on the horizontal plane
			/// </summary>
			[Serialize("LineAlignment")]
			property StringAlignment ^LineAlignment
			{
				StringAlignment ^get();
				void set(StringAlignment ^value);
			}

			/// <summary>
			/// Gets or sets the floating point value controling the size.
			/// </summary>
			[Serialize("Size")]
			property float Size
			{
				float get();
				void set(float value);
			}

			/// <summary>
			/// Gets or sets the style
			/// </summary>
			[Serialize("Style")]
			property FontStyle ^Style
			{
				FontStyle ^get();
				void set(FontStyle ^value);
			}

			/// <summary>
			/// Gets or sets the StringTrimming options
			/// </summary>
			[Serialize("Trimming")]
			property StringTrimming ^Trimming
			{
				StringTrimming ^get();
				void set(StringTrimming ^value);
			}





			#pragma endregion




			#pragma region IDisposable Members

			/// <summary>
			/// Disposes of the font, brush and format that are stored internally
			/// </summary>
			~TextFont();

			#pragma endregion
		};
	}
}
