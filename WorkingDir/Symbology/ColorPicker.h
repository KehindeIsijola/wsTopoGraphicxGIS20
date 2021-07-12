#pragma once

#include <string>
#include <vector>
#include <any>
#include "tangible_event.h"

//********************************************************************************************************
// Product Name: MapWindow.dll Alpha
// Description:  The core libraries for the MapWindow 6.0 project.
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
// The Original Code is MapWindow.dll
//
// The Initial Developer of this Original Code is Ted Dunsford. Created February 2008.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
// 9/21/09: Chris Wilson - aligned controls, removed min/max buttons, added help button, border
//          now fixeddialog, showontaskbar set to false
//********************************************************************************************************
using namespace MapWindow::Drawing;
using namespace MapWindow::Main;
namespace MapWindow
{
	namespace Forms
	{
		/// <summary>
		/// A form for selecting colors
		/// </summary>
		class ColorPicker : public System::Windows::Forms::Form
		{
	//		#region Events

			/// <summary>
			/// Occurs when the Apply button is pressed, implying to set the changes using the current colorbreak.
			/// </summary>
		public:
			TangibleEvent<EventHandler> *ChangesApplied = new TangibleEvent<EventHandler>();

	//		#endregion

	//		#region Private Variables



			// Designer variables
		private:
			GroupBox *grpPreview;
			Label *lblPreview;
			Components::mwStatusStrip *mwStatusStrip1;
			ToolStripStatusLabel *statusText;
			ToolStripProgressBar *statusProgress;
			Components::GradientControl *grdSlider;
			MapWindow::Components::DialogButtons *dialogButtons1;
			TableLayoutPanel *tableLayoutPanel1;
			HelpProvider *helpProvider1;

			IColorCategory *const _rasterCategory;

	//		#endregion

	//		#region Constructors

			/// <summary>
			/// Creates a new instance of this form.
			/// </summary>
		public:
			virtual ~ColorPicker()
			{
				this->Dispose(true);

				delete grpPreview;
				delete lblPreview;
				delete mwStatusStrip1;
				delete statusText;
				delete statusProgress;
				delete grdSlider;
				delete dialogButtons1;
				delete tableLayoutPanel1;
				delete helpProvider1;
				delete _rasterCategory;
				delete components;
			}

			ColorPicker();

		private:
			void GrdSliderGradientChanged(std::any sender, EventArgs *e);

			/// <summary>
			/// Constructs a new instance and sets it up for a specific color break
			/// </summary>
			/// <param name="rasterCategory"></param>
		public:
			ColorPicker(IColorCategory *rasterCategory);
			/// <summary>
			/// Constructs a new instance and sets up the colors, but won;t allow
			/// </summary>
			/// <param name="startColor"></param>
			/// <param name="endColor"></param>
			ColorPicker(Color *startColor, Color *endColor);



	//		#endregion







	//		#region Windows Form Designer generated code

			/// <summary>
			/// Required designer variable.
			/// </summary>
		private:
			System::ComponentModel::IContainer *components = nullptr;

			/// <summary>
			/// Required method for Designer support - do not modify
			/// the contents of this method with the code editor.
			/// </summary>
			void InitializeComponent();

	//		#endregion











	//		#region Properties

			/// <summary>
			/// Gets or sets the start color for this dialog
			/// </summary>
		public:
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in native C++:
//ORIGINAL LINE: [Category("Appearance"),Description("Gets or sets the start color for this dialog")] public Color LowColor
			Color *getLowColor() const;
			void setLowColor(Color *value);

			/// <summary>
			/// Gets or sets the end color for this dialog
			/// </summary>
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in native C++:
//ORIGINAL LINE: [Category("Appearance"), Description("Gets or sets the end color for this dialog")] public Color HighColor
			Color *getHighColor() const;
			void setHighColor(Color *value);

			/// <summary>
			/// Gets the IProgressHandler version of the status bar on this form
			/// </summary>
			IProgressHandler *getProgressHandler() const;


	//		#endregion

	//		#region Event Handlers

		private:
			void BtnCancelClick(std::any sender, EventArgs *e);

			void BtnOkClick(std::any sender, EventArgs *e);

			void LblPreviewPaint(std::any sender, PaintEventArgs *e);

	//		#endregion


	//		#region Private Methods

			/// <summary>
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
			void Dispose(bool disposing);

			void UpdatePreview(PaintEventArgs *e);


	//		#endregion

			void btnApply_Click(std::any sender, EventArgs *e);

			/// <summary>
			/// Fires the ChangesApplied event
			/// </summary>
		protected:
			virtual void OnChangesApplied();




		};
	}
}
