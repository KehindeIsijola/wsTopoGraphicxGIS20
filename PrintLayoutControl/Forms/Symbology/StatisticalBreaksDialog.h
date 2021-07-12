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
// The Initial Developer of this Original Code is Ted Dunsford. Created 9/27/2009 10:07:34 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Data;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Components;
using namespace TopoGraphicxGIS::Drawing;


namespace TopoGraphicxGIS
{
	namespace Forms
	{
		namespace Symbology
		{
			/// <summary>
			/// StatisticalBreaksDialog
			/// </summary>
			public ref class StatisticalBreaksDialog : System::Windows::Forms::Form
			{


			private:
				Panel ^panel1;
				Components::BreakSliderGraph ^breakSliderGraph1;
				Button ^btnOK;
				Button ^btnCancel;
				CheckBox ^chkShowMean;
				CheckBox ^chkShowStd;
				NumericUpDown ^nudColumns;
				Label ^label1;
				CheckBox ^chkLog;
				ComboBox ^cmbInterval;
				Label ^label2;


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
				virtual ~StatisticalBreaksDialog()
				{
					this->DisposeObject(true);
				}

			private protected:
				!StatisticalBreaksDialog()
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
				StatisticalBreaksDialog();

				#pragma endregion

				#pragma region Methods

				#pragma endregion

				#pragma region Properties
				/// <summary>
				/// Gets or sets the string field name to apply statistics to
				/// </summary>
				property String ^FieldName
				{
					String ^get();
					void set(String ^value);
				}



				/// <summary>
				/// Gets or sets the normalization field to apply statistics to.
				/// </summary>
				property String ^NormalizationField
				{
					String ^get();
					void set(String ^value);
				}

				/// <summary>
				/// Gets or sets the table that has the data row values to use for statistics.
				/// </summary>
				property DataTable ^Table
				{
					DataTable ^get();
					void set(DataTable ^value);
				}

				/// <summary>
				/// Gets or sets the feature scheme to use for coloring and existing break positions
				/// </summary>
				property IFeatureScheme ^Scheme
				{
					IFeatureScheme ^get();
					void set(IFeatureScheme ^value);
				}

				/// <summary>
				/// Gets or sets the title for the graph
				/// </summary>
				property String ^Title
				{
					String ^get();
					void set(String ^value);
				}

				#pragma endregion

				#pragma region Events

				#pragma endregion

				#pragma region Event Handlers





				#pragma endregion

				#pragma region Protected Methods

				/// <summary>
				/// Clean up any resources being used.
				/// </summary>
				/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
			private:
				void DisposeObject(bool disposing);



				#pragma endregion

				void chkShowStd_CheckedChanged(Object ^sender, EventArgs ^e);

				void chkShowMean_CheckedChanged(Object ^sender, EventArgs ^e);

				void nudColumns_ValueChanged(Object ^sender, EventArgs ^e);

				void chkLog_CheckedChanged(Object ^sender, EventArgs ^e);

				void StatisticalBreaksDialog_Load(Object ^sender, EventArgs ^e);

				void cmbInterval_SelectedIndexChanged(Object ^sender, EventArgs ^e);








			};
		}
	}
}
