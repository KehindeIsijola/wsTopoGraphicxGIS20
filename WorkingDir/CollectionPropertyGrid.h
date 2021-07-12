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
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/30/2009 8:55:03 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace MapWindow::Components;
using namespace MapWindow::Main;

namespace MapWindow
{
	namespace Forms
	{
		/// <summary>
		/// CollectionPropertyGrid
		/// </summary>
		class CollectionPropertyGrid : public System::Windows::Forms::Form
		{
	//		#region Events

			/// <summary>
			/// Occurs whenever the apply changes button is clicked, or else when the ok button is clicked.
			/// </summary>
		public:
			TangibleEvent<EventHandler> *ChangesApplied = new TangibleEvent<EventHandler>();

			/// <summary>
			/// Occurs whenever the add item is clicked.  This is because the Collection Property Grid
			/// doesn't necessarilly know how to create a default item.  (An alternative would be
			/// to send in a factory, but I think this will work just as well.)
			/// </summary>
			TangibleEvent<EventHandler> *AddItemClicked = new TangibleEvent<EventHandler>();

	//		#endregion

		private:
			Panel *panel1;
			SplitContainer *splitContainer1;
			CollectionControl *ccItems;
			PropertyGrid *propertyGrid1;
			DialogButtons *dialogButtons1;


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
			virtual ~CollectionPropertyGrid()
			{
				this->Dispose(true);

				delete panel1;
				delete splitContainer1;
				delete ccItems;
				delete propertyGrid1;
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
			CollectionPropertyGrid();

			/// <summary>
			/// Creates a new instance of CollectionPropertyGrid
			/// </summary>
			/// <param name="list">The INamedList to display</param>
			CollectionPropertyGrid(INamedList *list);

		private:
			void Configure();

			void ccItems_RemoveClicked(std::any sender, EventArgs *e);



	//		#endregion

	//		#region Methods

	//		#endregion

	//		#region Properties

			/// <summary>
			/// Gets or sets the tool that connects each item with a string name.
			/// </summary>
		public:
			INamedList *getNamedList() const;
			void setNamedList(INamedList *value);

	//		#endregion

	//		#region Events

	//		#endregion

	//		#region Event Handlers

		private:
			void ccItems_AddClicked(std::any sender, EventArgs *e);

			void ccItems_SelectedItemChanged(std::any sender, EventArgs *e);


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
			/// Occurs when the add button is clicked
			/// </summary>
		protected:
			virtual void OnAddClicked();

			/// <summary>
			/// Fires the ChangesApplied event
			/// </summary>
			virtual void OnApplyChanges();

	//		#endregion













		};
	}
}
