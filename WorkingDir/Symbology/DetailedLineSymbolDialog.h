#pragma once

#include <any>
#include "tangible_event.h"

//********************************************************************************************************
// Product Name: MapWindow.dll Alpha
// Description:  The core assembly for the MapWindow 6.0 distribution.
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specific language governing rights and 
// limitations under the License. 
//
// The Original Code is MapWindow.dll
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 9/11/2009 11:22:40 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace MapWindow::Drawing;

namespace MapWindow
{
	namespace Forms
	{
		/// <summary>
		/// DetailedLineSymbolDialog
		/// </summary>
		class DetailedLineSymbolDialog : public System::Windows::Forms::Form
		{
	//		#region Events

			/// <summary>
			/// Occurs whenever the apply changes button is clicked, or else when the ok button is clicked.
			/// </summary>
		public:
			TangibleEvent<EventHandler> *ChangesApplied = new TangibleEvent<EventHandler>();

	//		#endregion

		private:
			Panel *panel1;
			DetailedLineSymbolControl *detailedLineSymbolControl;
			MapWindow::Components::DialogButtons *dialogButtons1;

	//		#region Private Variables

			/// <summary>
			/// Required designer variable.
			/// </summary>
			System::ComponentModel::IContainer *components = nullptr;



	//		#endregion


	//		#region Windows Form Designer generated code

			/// <summary>
			/// Required method for Designer support - do not modify
			/// the contents of this method with the code editor.
			/// </summary>
		public:
			virtual ~DetailedLineSymbolDialog()
			{
				this->Dispose(true);

				delete panel1;
				delete detailedLineSymbolControl;
				delete dialogButtons1;
				delete components;
			}

		private:
			void InitializeComponent();

	//		#endregion

	//		#region Constructors

			/// <summary>
			/// Creates a new instance of CollectionPropertyGrid
			/// </summary>
		public:
			DetailedLineSymbolDialog();



			/// <summary>
			/// Creates a new line symbol dialog where only the original is specified and the
			/// duplicate is created.
			/// </summary>
			/// <param name="original"></param>
			DetailedLineSymbolDialog(ILineSymbolizer *original);

		private:
			void Configure();

	//		#endregion

	//		#region Methods

	//		#endregion

	//		#region Properties

			/// <summary>
			/// Gets or sets the symbolizer being used by this control.
			/// </summary>
		public:
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in native C++:
//ORIGINAL LINE: [Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility.Hidden)] public ILineSymbolizer Symbolizer
			ILineSymbolizer *getSymbolizer() const;
			void setSymbolizer(ILineSymbolizer *value);


	//		#endregion

	//		#region Events

	//		#endregion

	//		#region Event Handlers

		private:
			void btnApply_Click(std::any sender, EventArgs *e);

			void btnCancel_Click(std::any sender, EventArgs *e);


			void btnOk_Click(std::any sender, EventArgs *e);



	//		#endregion

	//		#region Protected Methods

			/// <summary>
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
			void Dispose(bool disposing);

			/// <summary>
			/// Fires the ChangesApplied event
			/// </summary>
		protected:
			virtual void OnApplyChanges();

	//		#endregion







		};
	}
}
