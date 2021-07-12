#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Components { ref class BreakSliderEventArgs; } }
namespace TopoGraphicxGIS { namespace Components { ref class StatisticalEventArgs; } }
namespace TopoGraphicxGIS { namespace Components { ref class BreakSlider; } }
namespace TopoGraphicxGIS { namespace Components { ref class BarGraph; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 9/27/2009 8:18:57 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Data;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Linq;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;


namespace TopoGraphicxGIS
{
	namespace Components
	{


		/// <summary>
		/// BreakSliderGraph
		/// </summary>
		[DefaultEvent("SliderMoved")]
		public ref class BreakSliderGraph : Control
		{
			/// <summary>
			/// Occurs when manual break sliding begins so that the mode can be 
			/// switched to manual, rather than showing equal breaks or something.
			/// </summary>
		public:
			event EventHandler<BreakSliderEventArgs^> ^SliderMoving;

			/// <summary>
			/// Occurs when a click in a range changes the slider that is selected.
			/// </summary>
			event EventHandler<BreakSliderEventArgs^> ^SliderSelected;

			/// <summary>
			/// Occurs after the slider has been completely repositioned.
			/// </summary>
			event EventHandler<BreakSliderEventArgs^> ^SliderMoved;


			/// <summary>
			/// Occurs after the statistics have been re-calculated.
			/// </summary>
			event EventHandler<StatisticalEventArgs^> ^StatisticsUpdated;


			#pragma region Private Variables

		private:
			initonly List<BreakSlider^> ^_breaks;
			DataTable ^_table;
			String ^_fieldName;
			String ^_normalizationField;
			int _maxSampleSize = 0;
			IFeatureScheme ^_scheme;
			BreakSlider ^_selectedSlider;
			Color ^_breakColor;
			Color ^_selectedBreakColor;
			bool _isDragging = false;
			bool _dragCursor = false;
			BorderStyle ^_borderStyle;

			List<double> ^_values;
			BarGraph ^_graph;
			System::Windows::Forms::ContextMenu ^_contextMenu;
			bool _isRaster = false;
			IRasterLayer ^_rasterLayer;
			IRaster ^_raster;
			IRasterSymbolizer ^_rasterSymbolizer;
			Statistics ^_statistics;
			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of BreakSliderGraph
			/// </summary>
		public:
			virtual ~BreakSliderGraph()
			{
				this->DisposeObject(true);
			}

		private protected:
			!BreakSliderGraph()
			{
				this->DisposeObject(false);
			}

		public:
			BreakSliderGraph();

			#pragma endregion

			#pragma region Methods


		private:
			void CategoryZoomClicked(Object ^sender, EventArgs ^e);

			/// <summary>
			/// Zooms so that the minimum is the minimum of the lowest category or else the
			/// minimum of the extents, and the maximum is the maximum of the largest category
			/// or else the maximum of the statistics.
			/// </summary>
		public:
			void ZoomToCategoryRange();

		private:
			void ResetZoomClicked(Object ^sender, EventArgs ^e);



			void ResetZoom();

			/// <summary>
			/// resets the breaks using the current settings, and generates a new set of 
			/// categories using the given interval method.
			/// </summary>
		public:
			void ResetBreaks();


			/// <summary>
			/// Selects one of the specific breaks.
			/// </summary>
			/// <param name="slider"></param>
			void SelectBreak(BreakSlider ^slider);

			/// <summary>
			/// occurs during a resize
			/// </summary>
			/// <param name="e"></param>
		protected:
			virtual void OnResize(EventArgs ^e) override;



			/// <summary>
			/// When the mouse wheel event occurs, this forwards the event to this contro.
			/// </summary>
		public:
			void DoMouseWheel(int delta, float x);

			/// <summary>
			/// Occurs when the mose down occurs
			/// </summary>
			/// <param name="e"></param>
		protected:
			virtual void OnMouseDown(MouseEventArgs ^e) override;

			/// <summary>
			/// Occurs when the slider moves
			/// </summary>
			virtual void OnSliderMoving();

			/// <summary>
			/// Handles the mouse move event
			/// </summary>
			/// <param name="e"></param>
			virtual void OnMouseMove(MouseEventArgs ^e) override;

			/// <summary>
			/// Handles the mouse up event
			/// </summary>
			/// <param name="e"></param>
			virtual void OnMouseUp(MouseEventArgs ^e) override;

			/// <summary>
			/// Given a break slider's new position, this will update the category related to that
			/// break.
			/// </summary>
			/// <param name="slider"></param>
		public:
			void UpdateCategory(BreakSlider ^slider);

			/// <summary>
			/// Returns the BreakSlider that corresponds to the specified mouse position, where
			/// the actual handle and divider represent the maximum of that range.
			/// </summary>
			/// <param name="location">The location, which can be anywhere to the left of the slider but to the 
			/// right of any other sliders.</param>
			/// <returns>The BreakSlider that covers the range that contains the location, or null.</returns>
			BreakSlider ^GetBreakAt(Point ^location);

			/// <summary>
			/// Fires the slider moved event
			/// </summary>
		protected:
			virtual void OnSliderMoved();

			/// <summary>
			/// Occurs during drawing
			/// </summary>
			/// <param name="g"></param>
			/// <param name="clip"></param>
			virtual void OnDraw(Graphics ^g, Rectangle ^clip);





			/// <summary>
			/// prevents flicker by preventing the white background being drawn here
			/// </summary>
			/// <param name="pevent"></param>
			virtual void OnPaintBackground(PaintEventArgs ^pevent) override;

			/// <summary>
			/// Custom drawing
			/// </summary>
			/// <param name="e"></param>
			virtual void OnPaint(PaintEventArgs ^e) override;


			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the border style for this control
			/// </summary>
		public:
			property BorderStyle ^BorderStyle
			{
				BorderStyle ^get();
				void set(BorderStyle ^value);
			}

			/// <summary>
			/// Gets the list of breaks that are currently part of this graph.
			/// </summary>
			property List<BreakSlider^> ^Breaks
			{
				List<BreakSlider^> ^get();
			}

			/// <summary>
			/// Gets or sets the color to use for the moveable breaks.
			/// </summary>
			property Color ^BreakColor
			{
				Color ^get();
				void set(Color ^value);
			}


			/// <summary>
			/// Gets or sets the color to use when a break is selected
			/// </summary>
			property Color ^BreakSelectedColor
			{
				Color ^get();
				void set(Color ^value);
			}



			/// <summary>
			/// Gets or sets the font color
			/// </summary>
			[Category("Appearance"), Description("Gets or sets the color for the axis labels")]
			property Color ^FontColor
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets the number of columns.  Setting this will recalculate the bins.
			/// </summary>
			[Category("Behavior"), Description("Gets or sets the number of columns representing the data histogram")]
			property int NumColumns
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// The method to use when breaks are calculated or reset
			/// </summary>
			property IntervalMethods ^IntervalMethod
			{
				IntervalMethods ^get();
				void set(IntervalMethods ^value);
			}


			/// <summary>
			/// Boolean, if this is true, the mean will be shown as a blue dotted line.
			/// </summary>
			[Category("Appearance"), Description("Boolean, if this is true, the mean will be shown as a blue dotted line.")]
			property bool ShowMean
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			/// Boolean, if this is true, the integral standard deviations from the mean will be drawn
			/// as red dotted lines.
			/// </summary>
			[Category("Appearance"), Description("Boolean, if this is true, the integral standard deviations from the mean will be drawn as red dotted lines.")]
			property bool ShowStandardDeviation
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			/// Gets or sets the data table for which the statistics should be applied
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property DataTable ^Table
			{
				DataTable ^get();
				void set(DataTable ^value);
			}

			/// <summary>
			/// Gets or sets the title of the graph.
			/// </summary>
			[Category("Appearance"), Description("Gets or sets the title of the graph.")]
			property String ^Title
			{
				String ^get();
				void set(String ^value);
			}

			/// <summary>
			/// Gets or sets the color to use for the graph title
			/// </summary>
			[Category("Appearance"), Description("Gets or sets the color to use for the graph title.")]
			property Color ^TitleColor
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets the font to use for the graph title
			/// </summary>
			[Category("Appearance"), Description("Gets or sets the font to use for the graph title.")]
			property Font ^TitleFont
			{
				Font ^get();
				void set(Font ^value);
			}



			/// <summary>
			/// Gets or sets the string field name
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property String ^Fieldname
			{
				String ^get();
				void set(String ^value);
			}

			/// <summary>
			/// Gets or sets the string normalization field
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property String ^NormalizationField
			{
				String ^get();
				void set(String ^value);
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
			/// Gets or sets the maximum sample size to use when calculating statistics.
			/// The default is 10000.
			/// </summary>
			[Category("Behavior"), Description("Gets or sets the maximum sample size to use when calculating statistics.")]
			property int MaximumSampleSize
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Gets the statistics that have been currently calculated for this graph.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property Statistics ^Statistics
			{
				Statistics ^get();
			}

			/// <summary>
			/// Gets or sets the scheme that is currently being used to symbolize the values.
			/// Setting this automatically updates the graph extents to the statistical bounds
			/// of the scheme.
			/// </summary>
			property IFeatureScheme ^Scheme
			{
				IFeatureScheme ^get();
				void set(IFeatureScheme ^value);
			}

			/// <summary>
			/// Gets or sets the raster layer.  This will also force this control to use
			/// the raster for calculations, rather than the dataset.
			/// </summary>
			property IRasterLayer ^RasterLayer
			{
				IRasterLayer ^get();
				void set(IRasterLayer ^value);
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


			#pragma endregion

			/// <summary>
			/// Given a scheme, this resets the graph extents to the statistical bounds.
			/// </summary>
			void ResetExtents();

			/// <summary>
			/// 
			/// </summary>
			void UpdateRasterBreaks();

			/// <summary>
			/// Given a scheme, this will build the break list to match approximately.  This does not
			/// force the interval method to build a new scheme.
			/// </summary>
			void UpdateBreaks();

		private:
			void UpdateBins();



			bool IsValidField(String ^fieldName);

			void ReadValues();
			void FillBins();

			/// <summary>
			/// Fires the statistics updated event
			/// </summary>
		protected:
			virtual void OnStatisticsUpdated();

			/// <summary>
			/// Fires the SliderSelected event
			/// </summary>
			/// <param name="slider"></param>
			virtual void OnSliderSelected(BreakSlider ^slider);

			/// <summary>
			/// Handles disposing to release unmanaged memory
			/// </summary>
			/// <param name="disposing"></param>
		private:
			void DisposeObject(bool disposing);




		};
	}
}
