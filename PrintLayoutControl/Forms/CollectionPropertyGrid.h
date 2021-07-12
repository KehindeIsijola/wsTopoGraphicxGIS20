#pragma once

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The core assembly for the TopoGraphicxGIS 6.0 distribution.
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specific language governing rights and 
// limitations under the License. 
//
// The Original Code is TopoGraphicxGIS.dll
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/30/2009 8:55:03 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Components;
using namespace TopoGraphicxGIS::Main;

namespace TopoGraphicxGIS
{
	namespace Forms
	{
		/// <summary>
		/// CollectionPropertyGrid
		/// </summary>
		public ref class CollectionPropertyGrid : System::Windows::Forms::Form
		{
			#pragma region Events

			/// <summary>
			/// Occurs whenever the apply changes button is clicked, or else when the ok button is clicked.
			/// </summary>
		public:
			event EventHandler ^ChangesApplied;

			/// <summary>
			/// Occurs whenever the add item is clicked.  This is because the Collection Property Grid
			/// doesn't necessarilly know how to create a default item.  (An alternative would be
			/// to send in a factory, but I think this will work just as well.)
			/// </summary>
			event EventHandler ^AddItemClicked;

			#pragma endregion

		private:
			Panel ^panel1;
			SplitContainer ^splitContainer1;
			CollectionControl ^ccItems;
			PropertyGrid ^propertyGrid1;
			DialogButtons ^dialogButtons1;


			#pragma region Private Variables

			/// <summary>
			/// Required designer variable.
			/// </summary>
			System::ComponentModel::IContainer ^components = nullptr;



			#pragma endregion


			#pragma region Windows Form Designer generated code

			/// <summary>
			/// Required method for Designer support - do not modify
			/// the contents of this method with the code editor.
			/// </summary>
		public:
			virtual ~CollectionPropertyGrid()
			{
				this->DisposeObject(true);
			}

		private protected:
			!CollectionPropertyGrid()
			{
				this->DisposeObject(false);
			}

		private:
			void InitializeComponent();

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of CollectionPropertyGrid
			/// </summary>
		public:
			CollectionPropertyGrid();

			/// <summary>
			/// Creates a new instance of CollectionPropertyGrid
			/// </summary>
			/// <param name="list">The INamedList to display</param>
			CollectionPropertyGrid(INamedList ^list);

		private:
			void Configure();

			void ccItems_RemoveClicked(Object ^sender, EventArgs ^e);



			#pragma endregion

			#pragma region Methods

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the tool that connects each item with a string name.
			/// </summary>
		public:
			property INamedList ^NamedList
			{
				INamedList ^get();
				void set(INamedList ^value);
			}

			#pragma endregion

			#pragma region Events

			#pragma endregion

			#pragma region Event Handlers

		private:
			void ccItems_AddClicked(Object ^sender, EventArgs ^e);

			void ccItems_SelectedItemChanged(Object ^sender, EventArgs ^e);


			void btnApply_Click(Object ^sender, EventArgs ^e);

			void btnCancel_Click(Object ^sender, EventArgs ^e);


			void btnOk_Click(Object ^sender, EventArgs ^e);



			#pragma endregion

			#pragma region Protected Methods

			/// <summary>
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
			void DisposeObject(bool disposing);

			/// <summary>
			/// Occurs when the add button is clicked
			/// </summary>
		protected:
			virtual void OnAddClicked();

			/// <summary>
			/// Fires the ChangesApplied event
			/// </summary>
			virtual void OnApplyChanges();

			#pragma endregion













		};
	}
}
