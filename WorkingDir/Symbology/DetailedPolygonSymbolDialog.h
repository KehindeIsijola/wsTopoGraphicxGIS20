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
// The Initial Developer of this Original Code is Ted Dunsford. Created 9/12/2009 11:29:25 AM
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
		/// DetailedPolygonSymbolDialog
		/// </summary>
		class DetailedPolygonSymbolDialog : public System::Windows::Forms::Form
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
			DetailedPolygonSymbolControl *detailedPolygonSymbolControl1;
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
			virtual ~DetailedPolygonSymbolDialog()
			{
				this->Dispose(true);

				delete panel1;
				delete detailedPolygonSymbolControl1;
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
			DetailedPolygonSymbolDialog();

			/// <summary>
			/// Creates a new DetailedPolygonSymbolControl using the specified
			/// </summary>
			/// <param name="original"></param>
			DetailedPolygonSymbolDialog(IPolygonSymbolizer *original);

		private:
			void Configure();


	//		#endregion

	//		#region Methods

	//		#endregion

	//		#region Properties

	//		#endregion

	//		#region Events

	//		#endregion

	//		#region Event Handlers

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
