//********************************************************************************************************
// Product Name: MapWindow.Layout.Elements.LayoutLegend
// Description:  The Legend element for use in the MapWindow Layout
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
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections.Generic;
using namespace System::Linq;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Drawing::Design;
using namespace System::Drawing::Text;
using namespace System::ComponentModel;
using namespace TopoGraphicxGIS::Map;
//using MapWindow.Forms;
//using MapWindow.Drawing;

namespace TopoGraphicxGIS {
    /// <summary>
    /// Draws a legend for the layout
    /// </summary>
    public ref class LayoutLegend : LayoutElement 
    {
        private LayoutMap^ _layoutMap;
        private Color _color;
        private Font _font;
        private TextRenderingHint _textHint;
        private LayoutControl^ _layoutControl;
        private int _numCol;
        private List<IMapLayer> _layers;

        #pragma region ------------------ Public Properties

        /// <summary>
        /// Gets or sets the layoutmap to use to base the legend on
        /// </summary>
        
	public: virtual [Browsable(true),Category("Symbol"), Editor(typeof(LayoutMapEditor),typeof(UITypeEditor))] 
		LayoutMap Map
        {
            get{ return _layoutMap;}
            set 
            {
                if (value != null && value != _layoutMap)
                {
                    _layoutMap = value;
                    _layers.Clear();
                    if (MapControl != null)
                    {
                        for (int i = 0; i < Map.MapControl.Layers.Count; i++)
                            _layers.Add(Map.MapControl.Layers[i]);
                    }

                    base.UpdateThumbnail();
                    base.OnInvalidate();
                }
                else if (value == null)
                {
                    _layers.Clear();
                }
            }
        }

        /// <summary>
        /// Gets or sets the layers to include in the legend
        /// </summary>
    public:     [Browsable(true), Category("Symbol"), Editor(typeof(LayoutLayerEditor),typeof(UITypeEditor))]
	virtual List<int> Layers
        {
            get 
            {
                if (MapControl == null)
                    return new List<int>();
                List<int> layerInts = new List<int>();
                for (int i = 0; i < Map.MapControl.Layers.Count; i++)
                    if (_layers.Contains(Map.MapControl.Layers[i])) layerInts.Add(i);
                return layerInts; 
            }
            set 
            {
                if (MapControl != null)
                {
                    _layers.Clear();
                    value.Sort();
                    value.Reverse();
                    foreach (int i in value)
                    {
                        if (i < Map.MapControl.Layers.Count)
                            _layers.Add(Map.MapControl.Layers[i]);
                    }
                }
                else
                {
                    _layers.Clear();
                }
                base.UpdateThumbnail(); 
                base.OnInvalidate(); 
            }
        }

        /// <summary>
        /// Gets or sets the font used to draw this text
        /// </summary>
	public: [Browsable(true), Category("Symbol")]
        virtual Font Font
        {
            get { return _font; }
            set { _font = value; base.UpdateThumbnail(); base.OnInvalidate(); }
        }

        /// <summary>
        /// Gets or sets the color of the text
        /// </summary>
	public: [Browsable(true), Category("Symbol")]
        virtual Color Color
        {
            get { return _color; }
            set { _color = value; base.UpdateThumbnail(); base.OnInvalidate(); }
        }

        /// <summary>
        /// Gets or sets the number of columns to use when rendering the legend
        /// </summary>
		public: [Browsable(true), Category("Symbol")]
        virtual int NumColumns
        {
            get { return _numCol; }
            set
            {
                if (value < 1)
                    _numCol = 1;
                else
                    _numCol = value;
                UpdateThumbnail();
                OnInvalidate();
            }
        }

        /// <summary>
        /// Gets or sets the hinting used to draw the text
        /// </summary>
		public: [Browsable(true), Category("Symbol")]
        virtual TextRenderingHint TextHint
        {
            get { return _textHint; }
            set { _textHint = value; base.UpdateThumbnail(); base.OnInvalidate(); }
        }

         /// <summary>
        /// Gets or sets a layout control
        /// </summary>
		public: [Browsable(false)]
        virtual LayoutControl LayoutControl
        {
            get { return _layoutControl; }
            set 
            { 
                _layoutControl = value;
                _layoutControl.ElementsChanged += LayoutControlElementsChanged;
            }
        }

        #pragma endregion

        #pragma region ------------------- event handlers

        /// <summary>
        /// Updates the scale bar if the map is deleted
        /// </summary>
        void LayoutControlElementsChanged(object sender, EventArgs e)
        {
            if (_layoutControl.LayoutElements.Contains(_layoutMap) == false)
                Map = null;
        }

        #pragma endregion

        #pragma region ------------------- public methods

        /// <summary>
        /// Constructor
        /// </summary>
		public: LayoutLegend()
        {
            Name = "Legend";
            _font = new Font("Arial", 10);
            _color = Color.Black;
            _textHint = TextRenderingHint.AntiAliasGridFit;
            _numCol = 1;
            _layers = gcnew List<IMapLayer>();
            ResizeStyle = ResizeStyle.NoScaling;
        }

        /// <summary>
        /// This gets called to instruct the element to draw itself in the appropriate spot of the graphics object
        /// </summary>
        /// <param name="g">The graphics object to draw to</param>
        /// <param name="printing">A boolean value indicating if the Draw code is being called to print</param>
		public: /*override*/ void Draw(Graphics^ g, bool printing)
        {
            //Make sure we don't get any null reference exceptions
            if (_layoutMap == null || _layoutMap->MapControl == null || _layoutMap->MapControl->Legend == null) return;

            //Makes sure that it is big enough to be drawn to
            if (Size.Width < 1 || Size.Height < 1) return;

            //Saves the old graphis settings
            TextRenderingHint oldTextHint = g->TextRenderingHint;
            g->TextRenderingHint = _textHint;
            Matrix^ oldTrans = g->Transform;

            //Calculates the size of each item and the max number of columns and rows
            SizeF^ itemSize = gcnew SizeF (Size.Width / NumColumns, g.MeasureString("SampleText", _font).Height + 4);
            int maxCol = Convert::ToInt32(Size.Width / itemSize.Width);
            int maxRow = Convert::ToInt32(Math.Floor(Size.Height / itemSize.Height));
            int col = 0;
            int row = 0;

            //Loops through all of the legend items and populates the legend
            foreach (IMapLayer mapLayer in _layers)
            {
                if (mapLayer.LegendItems == null)
                    DrawLegendItem(g, mapLayer, itemSize, ref col, ref row, ref maxCol, ref maxRow);
                else
                    DrawLegendList(g, mapLayer.LegendItems, itemSize, ref col, ref row, ref maxCol, ref maxRow);
            }

            //Restored the old graphics settings
            g->Transform = oldTrans;
            g->TextRenderingHint = oldTextHint;
        }

		private: void DrawLegendList(Graphics^ g, IEnumerable<ILegendItem^>^ items, SizeF itemSize, ref int col, int& row, int& maxCol, int& maxRow)
        {
            //If we are passed the max size return;
            if (col > maxCol)
                return;

            if (items == null || items.Count() == 0) return;
            List<ILegendItem^>^ itemList = items->ToList();



            for (int i = itemList->Count - 1; i >= 0; i--)
            {
                if (itemList[i].LegendItems == null)
                {
                    DrawLegendItem(g, itemList[i], itemSize, col, row, maxCol, maxRow);
                }
                else
                    DrawLegendList(g, itemList[i].LegendItems, itemSize, col, row, maxCol, maxRow);
            }
            
        }


		private: void DrawLegendItem(Graphics^ g, ILegendItem^ item, SizeF itemSize, int &col, int &row, int &maxCol, int &maxRow)
        {
            if (row >= maxRow)
            {
                row = 0;
                col++;
                if (col > maxCol)
                    return;
            }

            g->TranslateTransform(LocationF.X + (col * itemSize.Width), LocationF.Y + (row * itemSize.Height));
            item->PrintLegendItem(g, _font, _color, itemSize);
            g->TranslateTransform(-(LocationF.X + (col * itemSize.Width)), -(LocationF.Y + (row * itemSize.Height)));
            row++;
        }

        #pragma endregion
    }
}
