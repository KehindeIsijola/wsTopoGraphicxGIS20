#pragma once

#include "../ColorPanelStyle.h"

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  Low level interfaces that allow separate components to use objects that are defined
//               in completely independant libraries so long as they satisfy the basic interface requirements.
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either express or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from TopoGraphicxGIS.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 3/2/2008 6:29:44 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace System::ComponentModel;
using namespace System::Collections::Generic;
using namespace System::Diagnostics;
using namespace System::Text;
//using TopoGraphicxGIS.PluginInterfaces;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Drawing;
namespace TopoGraphicxGIS
{
	namespace Components
	{
		/// <summary>
		/// This component allows customization of how log messages are sent
		/// </summary>
		private ref class ColorBreakPanel : Panel
		{
			#pragma region Events

			/// <summary>
			/// Occurs if someone changes the color breaks in use.
			/// </summary>
		public:
			event EventHandler ^DataChanged;

			/// <summary>
			/// Occurs when this entity was refreshed by internal actions
			/// </summary>
			event EventHandler ^Refreshed;

			/// <summary>
			/// This is used to coordinate when the EditBox from other panels should be hidden.
			/// </summary>
			event EventHandler ^EditBoxHidden;

			/// <summary>
			/// Occurs when the selection from this panel has been cleared
			/// </summary>
			event EventHandler ^SelectionCleared;

			/// <summary>
			/// Occurs when the has-error condition for the whole pannel has changed.
			/// </summary>
			event EventHandler ^StatusUpdated;

			#pragma endregion

			#pragma region Private Variables

		private:
			IList<IColorCategory^> ^_colorBreaks;
			Color ^_highlightColor = SystemColors::Highlight;
			Color ^_highlightTextColor = SystemColors::HighlightText;
			Color ^_errorColor = Color::Salmon;
			SolidBrush ^_highlightBrush;
			SolidBrush ^_highlightTextBrush;
			SolidBrush ^_backBrush;
			SolidBrush ^_foreBrush;
			SolidBrush ^_errorBrush;
			ColorPanelStyle _contentStyle = safe_cast<ColorPanelStyle>(0);
			int _startIndex = 0;
			int _itemSpacing = 2;
			HorizontalAlignment ^_horizontalAlignment;
			int _itemHeight = -1; // use font size and item spacing to estimate this.
			TextBox ^txtEditBox;
			bool _textBoxEdited = false;
			int _editIndex = -1; // The index in ColorBreaks of the member being currently edited
			bool _isEditing = false;
			LayerTypes ^_layerType;
			ToolTip ^ttHelp;

			int _lastMouseIndex = 0;
			Point ^_lastMousePosition;
			bool _lastIndexTipShown = false;
			Point ^_lastTickPosition;

			bool _hasEditError = false;
			bool _hasErrors = false;
			Timer ^tmrTip;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of a ColorBreakPanel
			/// </summary>
		public:
			virtual ~ColorBreakPanel()
			{
				this->DisposeObject(true);
			}

		private protected:
			!ColorBreakPanel()
			{
				this->DisposeObject(false);
			}

		public:
			ColorBreakPanel();

		private:
			void ColorBreakPanel_MouseLeave(Object ^sender, EventArgs ^e);

			void tmrTip_Tick(Object ^sender, EventArgs ^e);

			void ColorBreakPanel_MouseMove(Object ^sender, MouseEventArgs ^e);

			void ShowTip();

			/// <summary>
			/// Boolean, true if there is a non-numeric value field entered for a Raster
			/// </summary>
		public:
			property bool HasErrors
			{
				bool get();
				void set(bool value);
			}





			/// <summary>
			/// Captures the KeyDown event
			/// </summary>
			/// <param name="e">The key to capture.</param>
		protected:
			virtual void OnKeyDown(KeyEventArgs ^e) override;



		private:
			void txtEditBox_TextChanged(Object ^sender, EventArgs ^e);

			/// <summary>
			/// Fires the StatusUpdated event
			/// </summary>
		protected:
			virtual void OnStatusUpdate();

			/// <summary>
			/// This tests numeric values for rasters as the text is actively changed.
			/// </summary>
		private:
			void UpdateStatus();

			// Tests to see if the values are numeric and shows red if 
			// there is an error, updates status, tooltips but doesn't change break values
			void CheckNumericValues();

			void txtEditBox_Validating(Object ^sender, CancelEventArgs ^e);

			void ValidateTextbox();

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Clears the selected breaks
			/// </summary>
		public:
			virtual void ClearSelection();


			/// <summary>
			/// Hides the edit box, forcing validation if necessary
			/// </summary>
			void HideEditBox();

			/// <summary>
			/// Obtains the IColorCategory being represented at the specified y Position on this control.
			/// </summary>
			/// <param name="y">The integer specifying the position with 0 being the top of the control.</param>
			/// <returns>An IColorCategory</returns>
			IColorCategory ^GetItemAt(int y);

			/// <summary>
			/// Obtains the index of the IColorCategory being represeted at the specified y position on this control.
			/// </summary>
			/// <param name="y">The integer specifying the position with 0 being the top of the control</param>
			/// <returns>An IColorCategory</returns>
			int GetIndexAt(int y);

			#pragma endregion




			#pragma region Properties

			/// <summary>
			/// Gets or sets the background color for this panel
			/// </summary>
			[Category("Appearance"), Description("Gets or sets the background color for this panel")]
			property Color ^BackColor
			{
				virtual Color ^get() override;
				virtual void set(Color ^value) override;
			}

			/// <summary>
			/// Gets or sets the highlight color to use to mark errors.
			/// </summary>
			[Category("Appearance"), Description("Gets or sets the background for Non-numeric Raster values.")]
			property Color ^ErrorColor
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets the foreground color for this panel
			/// </summary>
			[Category("Appearance"), Description("Gets or sets the foreground color for this panel")]
			property Color ^ForeColor
			{
				virtual Color ^get() override;
				virtual void set(Color ^value) override;
			}






			/// <summary>
			/// A list of colorbreaks that are the inventory of what should be drawn on this panel.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property IList<IColorCategory^> ^ColorBreaks
			{
				IList<IColorCategory^> ^get();
				void set(IList<IColorCategory^> ^value);
			}

			/// <summary>
			/// Gets or sets which characteristic of the ColorCategory will be displayed in this panel.
			/// </summary>
			[Category("Behavior"), Description("Gets or sets which characteristic of the ColorCategory will be displayed in this panel.")]
			property ColorPanelStyle ContentStyle
			{
				ColorPanelStyle get();
				void set(ColorPanelStyle value);
			}

			/// <summary>
			/// Gets or sets the EditBox in case external events need to control this.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property TextBox ^EditBox
			{
				TextBox ^get();
				void set(TextBox ^value);
			}

			/// <summary>
			/// Boolean, true if the edit box is visible
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property bool IsEditing
			{
				bool get();
			}

			/// <summary>
			/// Gets or sets an integer value showing how much white space to attempt to surround each item with on the top and bottom.
			/// </summary>
			[Category("Appearance"), Description("Gets or sets an integer value showing how much white space to attempt to surround each item with on the top and bottom, or the justification side.")]
			property int ItemSpacing
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Gets the height of each item.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property int ItemHeight
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Gets or sets the color to use in the background when selecting a row.
			/// </summary>
			[Category("Appearance"), Description("Gets or sets the color to use in the background when selecting a row.")]
			property Color ^HighlightColor
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets the color to use for the text in selected a rows.
			/// </summary>
			[Category("Appearance"), Description("Gets or sets the color to use for the text in selected a rows.")]
			property Color ^HighlightTextColor
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets how the text or items should be positioned inside this panel.
			/// </summary>
			[Category("Behavior"), Description("Gets or sets how the text or items should be positioned inside this panel.")]
			property HorizontalAlignment ^HorizontalAlignment
			{
				HorizontalAlignment ^get();
				void set(HorizontalAlignment ^value);
			}

			/// <summary>
			/// Gets or sets the layer type (for validation purposes.)
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property LayerTypes ^LayerType
			{
				LayerTypes ^get();
				void set(LayerTypes ^value);
			}


			/// <summary>
			/// Gets or sets the index of the first item to be displayed in this panel.
			/// </summary>
			[Category("Behavior"), Description("Gets or sets the index of the first item to be displayed in this panel.")]
			property int StartIndex
			{
				int get();
				void set(int value);
			}


			#pragma region HiddenProperties


			/// <summary>
			/// Hidden
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property bool AutoScroll
			{
				bool get() new;
				void set(bool value) new;
			}

			/// <summary>
			/// Hidden
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property System::Drawing::Point ^AutoScrollOffset
			{
				System::Drawing::Point ^get() new;
				void set(System::Drawing::Point ^value) new;
			}

			/// <summary>
			/// Hidden
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property bool AllowDrop
			{
				bool get() new;
				void set(bool value) new;
			}

			/// <summary>
			/// Hidden
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property bool AutoSize
			{
				bool get() new;
				void set(bool value) new;
			}

			/// <summary>
			/// Hidden
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property AutoSizeMode ^AutoSizeMode
			{
				AutoSizeMode ^get() new;
				void set(AutoSizeMode ^value) new;
			}

			/// <summary>
			/// Hidden
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property Image ^BackgroundImage
			{
				Image ^get() new;
				void set(Image ^value) new;
			}

			/// <summary>
			/// Hidden
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property ImageLayout ^BackgroundImageLayout
			{
				ImageLayout ^get() new;
				void set(ImageLayout ^value) new;
			}

			/// <summary>
			/// Hidden
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property BindingContext ^BindingContext
			{
				BindingContext ^get() new;
				void set(BindingContext ^value) new;
			}

			/// <summary>
			/// Hidden
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property System::Windows::Forms::Layout::LayoutEngine ^LayoutEngine
			{
				System::Windows::Forms::Layout::LayoutEngine ^get() new;
			}

			/// <summary>
			/// Hidden
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property Size ^MaximumSize
			{
				virtual Size ^get() override;
				virtual void set(Size ^value) override;
			}

			/// <summary>
			/// Hidden
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property Size ^MinimumSize
			{
				virtual Size ^get() override;
				virtual void set(Size ^value) override;
			}

			/// <summary>
			/// Hidden
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property RightToLeft ^RightToLeft
			{
				virtual RightToLeft ^get() override;
				virtual void set(RightToLeft ^value) override;
			}

			/// <summary>
			/// Hidden
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property String ^Text
			{
				String ^get() new;
				void set(String ^value) new;
			}

			#pragma endregion

			#pragma endregion



			#pragma region Event Handlers

			// Receives the mouse down and determines whether to edit
		private:
			void ColorBreakPanel_MouseDown(Object ^sender, MouseEventArgs ^e);


			#pragma endregion

			#pragma region Protected Methods

			/// <summary>
			/// Disposes brushes
			/// </summary>
			/// <param name="disposing">Bool disposing</param>
			void DisposeObject(bool disposing);

			/// <summary>
			/// Fires the SelectionCleared event (and sets all members to the unselected state)
			/// </summary>
		protected:
			virtual void OnClearSelection();

			/// <summary>
			/// Fires the DataChanged event
			/// </summary>
			virtual void OnDataChanged();

			/// <summary>
			/// Controls the drawing of each item.  Overridding this places you directly at the stage where
			/// the backbuffer is being drawn to and e.ClipRectangle is the item bounds.
			/// </summary>
			/// <param name="item">The Icolorbreak to draw</param>
			/// <param name="e">A PaintEventArgs with the Graphics surface and the ClipRectangle</param>
			virtual void OnDrawItem(IColorCategory ^item, PaintEventArgs ^e);



			/// <summary>
			/// Fires the EditBoxHidden event
			/// </summary>
			virtual void OnHideEditBox();

			/// <summary>
			/// Paints the background, or in the case of actual drawing, prevents it.
			/// </summary>
			/// <param name="e">PaintEventArgs</param>
			virtual void OnPaintBackground(PaintEventArgs ^e) override;



			/// <summary>
			/// Paints the scene.  This can be overridden for custom drawing.
			/// </summary>
			/// <param name="e">PaintEventArgs</param>
			virtual void OnPaint(PaintEventArgs ^e) override;

			/// <summary>
			/// Fires the Refreshed event.
			/// </summary>
			virtual void OnRefresh();





			#pragma endregion


			#pragma region Private Methods

			/// <summary>
			/// Copies values from the text box if it is visible and fires the DataChanged event.
			/// </summary>
		private:
			void UpdateValues();

			#pragma endregion

		};
	}
}
