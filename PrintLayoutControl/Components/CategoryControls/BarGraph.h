#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Components { ref class ColorRange; } }
namespace TopoGraphicxGIS { namespace Components { ref class TextFont; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 10/4/2009 10:42:27 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace TopoGraphicxGIS::Drawing;

namespace TopoGraphicxGIS
{
	namespace Components
	{


		/// <summary>
		/// The bar graph, when given a rectangular frame to work in, calculates appropriate bins
		/// from values, and draws the various labels and bars necessary.
		/// </summary>
		public ref class BarGraph : IDisposable
		{
			#pragma region Private Variables

		private:
			List<ColorRange^> ^_colorRanges;
			array<int> ^_bins;
			int _maxBinCount = 0;
			int _numColumns = 0;
			String ^_title;
			TextFont ^_titleFont;
			int _titleHeight = 0;
			int _countTextWidth = 0;
			int _axisTextHeight = 0;
			bool _showMean = false;
			bool _showStandardDeviation = false;
			int _minHeight = 0;
			bool _logY = false;
			int _width = 0;
			int _height = 0;
			TextFont ^_font;
			double _minimum = 0;
			double _maximum = 0;
			ColorRange ^_selectedRange;
			double _mean = 0;
			double _std = 0;
			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of BarGraph
			/// </summary>
		public:
			BarGraph(int width, int height);

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Gets the bounding rectangle for the actual graph itself
			/// </summary>
			Rectangle ^GetGraphBounds();



			#pragma endregion



			#pragma region Properties

			/// <summary>
			/// Gets or sets the array of integers that represent the positive integer value stored in 
			/// each bar.
			/// </summary>
			property array<int> ^Bins
			{
				array<int> ^get();
				void set(array<int> ^value);
			}

			/// <summary>
			/// Gets or sets the list of color ranges that control how the colors are drawn to the graph.
			/// </summary>
			property List<ColorRange^> ^ColorRanges
			{
				List<ColorRange^> ^get();
				void set(List<ColorRange^> ^value);
			}

			/// <summary>
			/// Gets or sets the Font for text like the axis labels
			/// </summary>
			property TextFont ^Font
			{
				TextFont ^get();
				void set(TextFont ^value);
			}

			/// <summary>
			/// Gets or sets the integer height
			/// </summary>
			property int Height
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Gets or sets a boolean that indicates whether or not count values should be drawn with
			/// heights that are proportional to the logarithm of the count, instead of the count itself.
			/// </summary>
			property bool LogY
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			/// Gets or sets the integer maximum from all of the current bins.
			/// </summary>
			property int MaxBinCount
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// This doesn't affect the statistical minimum or maximum, but rather the current view extents.
			/// </summary>
			property double Maximum
			{
				double get();
				void set(double value);
			}

			/// <summary>
			/// The mean line can be drawn if it is in the view range.  This is the statistical mean
			/// for all the values, not just the values currently in view.
			/// </summary>
			property double Mean
			{
				double get();
				void set(double value);
			}

			/// <summary>
			/// Gets or sets the double standard deviation.  If ShowStandardDeviation is true, then
			/// they will be represented by red lines on either side of the mean.
			/// </summary>
			property double StandardDeviation
			{
				double get();
				void set(double value);
			}


			/// <summary>
			/// Very small counts frequently dissappear next to big counts.  One strategey is to use a 
			/// minimum height, so that the difference between 0 and 1 is magnified on the columns.
			/// </summary>
			property int MinHeight
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Gets or sets the maximum extent for this graph.  This doesn't affect the numeric statistics,
			/// but only the current view of that statistics.
			/// </summary>
			property double Minimum
			{
				double get();
				void set(double value);
			}


			/// <summary>
			/// Gets or sets the number of columns.  Setting this will recalculate the bins.
			/// </summary>
			property int NumColumns
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Gets or sets the color range.
			/// </summary>
			property ColorRange ^SelectedRange
			{
				ColorRange ^get();
				void set(ColorRange ^value);
			}


			/// <summary>
			/// Boolean, if this is true, the mean will be shown as a blue dotted line.
			/// </summary>
			property bool ShowMean
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			/// Boolean, if this is true, the integral standard deviations from the mean will be drawn
			/// as red dotted lines.
			/// </summary>
			property bool ShowStandardDeviation
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			/// Gets or sets the title of the graph.
			/// </summary>
			property String ^Title
			{
				String ^get();
				void set(String ^value);
			}



			/// <summary>
			/// Gets or sets the font to use for the graph title
			/// </summary>
			property TextFont ^TitleFont
			{
				TextFont ^get();
				void set(TextFont ^value);
			}

			/// <summary>
			/// Gets or sets the width of this graph in pixels.
			/// </summary>
			property int Width
			{
				int get();
				void set(int value);
			}



			#pragma endregion

			/// <summary>
			/// Draws the graph, the colored bins, selected region, and any text, but not any sliders.
			/// </summary>
			/// <param name="g"></param>
			/// <param name="clip"></param>
			void Draw(Graphics ^g, Rectangle ^clip);
		private:
			void DrawColumns(Graphics ^g, Rectangle ^clip);

			/// <summary>
			/// Given a double value, this returns the floating point position on this graph,
			/// based on the current minimum, maximum values.
			/// </summary>
			/// <param name="value">The double value to locate</param>
			/// <returns>A floating point X position</returns>
		public:
			float GetPosition(double value);
			/// <summary>
			/// Given a floating point X coordinate (relative to the control, not just the graph)
			/// this will return the double value represented by that location.
			/// </summary>
			/// <param name="position">The floating point position</param>
			/// <returns>The double value at the specified X coordinate</returns>
			double GetValue(float position);

		private:
			void DrawSelectionHighlight(Graphics ^g, Rectangle ^clip, Rectangle ^gb);


			/// <summary>
			/// Gets the real data value at the center of one of the bins.
			/// </summary>
			/// <param name="binIndex"></param>
			/// <returns></returns>
		public:
			double CenterValue(int binIndex);


		private:
			static String ^Format(double value);

			/// <summary>
			/// Draws only the text for this bar graph.  This will also calculate some critical
			/// font measurements to help size the internal part of the graph.
			/// </summary>
			/// <param name="g"></param>
		public:
			void DrawText(Graphics ^g);


			#pragma region IDisposable Members

			/// <summary>
			/// Disposes the font and titlefont
			/// </summary>
			~BarGraph();

			#pragma endregion
		};
	}
}
