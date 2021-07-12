//********************************************************************************************************
// Product Name: MapWindow.Layout.Elements.LayoutScaleBar
// Description:  The scale bar element for use in the MapWindow Layout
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
// The Original Code is MapWindow.dll Version 6.0
//
// The Initial Developer of this Original Code is Brian Marchionni. Created in Jul, 2009.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
// ------------------|------------|---------------------------------------------------------------
// Ted Dunsford      | 8/28/2009  | Cleaned up some code formatting using resharper
//********************************************************************************************************

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Design;
using namespace System::Drawing::Text;
using namespace System::ComponentModel;
//using MapWindow.Forms;

namespace TopoGraphicxGIS {
	/// <summary>
    /// A scale bar control that can be linked to a map and provide a dynamic scale bar for the print layout
    /// </summary>
    public ref class LayoutScaleBar : LayoutElement 
    {
        private: LayoutMap^ _layoutMap;
        private: Color _color;
        private: Font _font;
        private: TextRenderingHint _textHint;
        private: ScaleBarUnits _unit;
		private: System::String _unitText;
        private: int _numBreaks;
        private: bool _breakBeforeZero;
        private: PrintLayOutControl^ _layoutControl;

        #pragma region ------------------ Public Properties

        /// <summary>
        /// Gets or sets the Map control that the scale bar uses for measurement decisions
        /// </summary>
	public:
        [Browsable(true),Category("Symbol"),Editor(typeof(LayoutMapEditor),typeof(UITypeEditor))]
		/*virtual*/ 
		property LayoutMap^ Map
        {
			LayoutMap^ get() { return _layoutMap;}
            void set(LayoutMap^ value)
			{ 
				_layoutMap = value;
				base::UpdateThumbnail(); 
				base::OnInvalidate(); 
			}
        }

        /// <summary>
        /// Gets or sets the font used to draw this text
        /// </summary>
	public:
        [Browsable(true), Category("Symbol")]
		property Font font
        {
			Font get() { return _font; }
            void set(Font value)
			{ 
				_font = value;
				base::UpdateThumbnail(); 
				base::OnInvalidate(); 
			}
        }

        /// <summary>
        /// Gets or sets the color of the text
        /// </summary>
	public:
        [Browsable(true), Category("Symbol")]
		property Color color
        {
			Color get() { return _color; }
			void set(Color value) 
			{ 
				_color = value;
				base::UpdateThumbnail(); 
				base::OnInvalidate(); 
			}
        }

        /// <summary>
        /// Gets or sets the hinting used to draw the text
        /// </summary>
	public:
        [Browsable(true), Category("Symbol")]
		property TextRenderingHint TextHint
        {
			TextRenderingHint get() { return _textHint; }
            void set(TextRenderingHint value)
			{ 
				_textHint = value;
				base::UpdateThumbnail(); 
				base::OnInvalidate(); 
			}
        }

        /// <summary>
        /// Gets or sets the number of breaks the scale bar should have
        /// </summary>
	public:
        [Browsable(true), Category("Symbol")]
		property int NumberOfBreaks
        {
            int get() { return _numBreaks; }
            void set(int value)
			{ 
				_numBreaks = value; 
				base::UpdateThumbnail(); 
				base::OnInvalidate(); 
			}
        }

        /// <summary>
        /// Gets or sets the unit to use for the scale bar
        /// </summary>
	public:
        [Browsable(true), Category("Symbol")]
		property ScaleBarUnits Unit
        {
			ScaleBarUnits get() { return _unit; }
            void set(ScaleBarUnits value)
			{ 
				_unit = value;
				base::UpdateThumbnail(); 
				base::OnInvalidate(); 
			}
        }

        /// <summary>
        /// Gets or sets a property indicating is break should be present before the 0
        /// </summary>
		public:
        [Browsable(true), Category("Symbol")]
		property bool BreakBeforeZero
        {
            bool get() { return _breakBeforeZero; }
            void set(bool value) 
			{ 
				_breakBeforeZero = value; 
				base::UpdateThumbnail(); 
				base::OnInvalidate(); 
			}
        }

        /// <summary>
        /// Gets or sets the unit text to display after the scale bar
        /// </summary>
		public:
        [Browsable(true), Category("Symbol")]
		property System::String UnitText
        {
			System::String get() { return _unitText; }
            void set(System::String value)
			{ 
				_unitText = value; 
				base::UpdateThumbnail(); 
				base::OnInvalidate(); 
			}
        }

        /// <summary>
        /// Gets or sets a layout control
        /// </summary>
 		public:
       [Browsable(false)]
		property PrintLayOutControl^ LayoutControl
        {
			PrintLayOutControl^ get() { return _layoutControl; }
            void set(PrintLayOutControl^ value)
            { 
                _layoutControl = value;
                _layoutControl->ElementsChanged += LayoutControlElementsChanged;
            }
        }

        #pragma endregion

        #pragma region ------------------- event handlers

        /// <summary>
        /// Updates the scale bar if the map is deleted
        /// </summary>
        void LayoutControlElementsChanged(Object^ sender, EventArgs^ e)
        {
            if (_layoutControl->LayoutElements->Contains(_layoutMap) == false)
                Map = nullptr;
        }

        #pragma endregion

        #pragma region ------------------- public methods

        /// <summary>
        /// Constructor
        /// </summary>
		public:
		LayoutScaleBar()
        {
            Name = "Scale Bar";
            _font = gcnew Font("Arial", 10);
            _color = Color::Black;
            _unit = ScaleBarUnits::Kilometers;
            _unitText = "km";
            _numBreaks = 4;
            _textHint = TextRenderingHint::AntiAliasGridFit;
            ResizeStyle = ResizeStyle::HandledInternally;
        }
protected:
	/// <summary>
	/// Clean up any resources being used.
	/// </summary>
		~LayoutScaleBar()
	{
		if (components)
		{
			delete components;
		}
	}

        /// <summary>
        /// This gets called to instruct the element to draw itself in the appropriate spot of the graphics object
        /// </summary>
        /// <param name="g">The graphics object to draw to</param>
        /// <param name="printing">Boolean, true if printing to an actual print document</param>
        public:
		override void Draw(Graphics^ g, bool printing)
        {
            if (_layoutMap == nullptr || _layoutMap->Scale == 0) return;

            //Sets up the pens and brushes
            Brush^ scaleBrush = gcnew SolidBrush(_color);
            Pen^ scalePen = gcnew Pen(scaleBrush);

            //Calculates the width of one break in greographic units
            float unitLegnth = g->MeasureString(_unitText, _font)->Width * 2;
            float widthNoUnit = (Size->Width - unitLegnth);
            Int64 geoBreakWidth = Convert::ToInt64((widthNoUnit / 100 * _layoutMap::Scale) / GetConversionFactor(_unit->ToString()) / (_numBreaks));

            //If the geobreakWidth is less than 1 we return and don't draw anything
            if (geoBreakWidth < 1)
                return;

            //Save the old transform
            System::Drawing::Drawing2D::Matrix^ oldTransform = g->Transform;
            g->TranslateTransform(Location->X, Location->Y);
            TextRenderingHint oldHint = g->TextRenderingHint;
            g->TextRenderingHint = _textHint;

            double n = Math::Pow(10, geoBreakWidth->ToString()->Length - 1);
            geoBreakWidth = Convert::ToInt64(Math::Floor(geoBreakWidth / n) * n);
            Int64 breakWidth = Convert::ToInt64((1.0D * geoBreakWidth / _layoutMap->Scale) * GetConversionFactor(_unit->ToString()) * 100.0D);
            float fontHeight = g->MeasureString(geoBreakWidth->ToString(), _font)->Height;
            float leftStart = g->MeasureString(Math::Abs(geoBreakWidth).ToString(), _font)->Width / 2F;

            //Decides if a break should be drawn before the zero
            int startBreak = 0;
            if (_breakBeforeZero)
                startBreak = -1;

            g->DrawLine(scalePen, leftStart, fontHeight * 1.6f, leftStart + (breakWidth * _numBreaks), fontHeight * 1.6f);

            g->DrawString("1 : " + String::Format("{0:0,0}", Map::Scale), _font, scaleBrush, leftStart - (g->MeasureString(Math::Abs(geoBreakWidth * startBreak)->ToString(), _font)->Width / 2), fontHeight * 2.5F);

            for (int i = startBreak; i <= _numBreaks + startBreak; i++)
            {
                g->DrawLine(scalePen, leftStart, fontHeight * 1.1f, leftStart, fontHeight + (fontHeight * 1.1f));
                g->DrawString(Math::Abs(geoBreakWidth * i)->ToString(), _font, scaleBrush, leftStart - (g->MeasureString(Math::Abs(geoBreakWidth * i)->ToString(), _font)->Width / 2), 0);
                leftStart = leftStart + breakWidth;
            }
            g->DrawString(_unitText, _font, scaleBrush, leftStart - breakWidth + (fontHeight / 2), fontHeight * 1.1f);

            //Restore the old transform
            g->Transform = oldTransform;
            g->TextRenderingHint = oldHint;
            
        }

        /// <summary>
        /// Returns the conversion factor between the map units and inches
        /// </summary>
        /// <param name="mapWinUnits">A string represing the MapUnits</param>
        /// <returns>A double representing the conversion factor between MapUnits and inches. If something goes wrong we return 0</returns>
        private: 
		static double GetConversionFactor(String mapWinUnits)
        {
            switch (mapWinUnits.ToLower())
            {
                case "lat/long":
                    return (4366141.73);
                case "meters":
                    return (39.3700787);
                case "centimeters":
                    return (0.393700787);
                case "feet":
                    return (12);
                case "inches":
                    return (1);
                case "kilometers":
                    return (39370.0787);
                case "miles":
                    return (63360);
                case "millimeters":
                    return (0.0393700787);
                case "yards":
                    return (36);
                default:
                    return (0);
            }
        }

        #pragma endregion
    }
}
