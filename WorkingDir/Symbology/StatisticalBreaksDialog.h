#pragma once

#include <string>
#include <vector>
#include <any>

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 9/27/2009 10:07:34 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace MapWindow::Components;
using namespace MapWindow::Drawing;


namespace MapWindow
{
	namespace Forms
	{
		namespace Symbology
		{
			/// <summary>
			/// StatisticalBreaksDialog
			/// </summary>
			class StatisticalBreaksDialog : public System::Windows::Forms::Form
			{


			private:
				Panel *panel1;
				Components::BreakSliderGraph *breakSliderGraph1;
				Button *btnOK;
				Button *btnCancel;
				CheckBox *chkShowMean;
				CheckBox *chkShowStd;
				NumericUpDown *nudColumns;
				Label *label1;
				CheckBox *chkLog;
				ComboBox *cmbInterval;
				Label *label2;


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
				virtual ~StatisticalBreaksDialog()
				{
					this->Dispose(true);

					delete panel1;
					delete breakSliderGraph1;
					delete btnOK;
					delete btnCancel;
					delete chkShowMean;
					delete chkShowStd;
					delete nudColumns;
					delete label1;
					delete chkLog;
					delete cmbInterval;
					delete label2;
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
				StatisticalBreaksDialog();

		//		#endregion

		//		#region Methods

		//		#endregion

		//		#region Properties
				/// <summary>
				/// Gets or sets the string field name to apply statistics to
				/// </summary>
				std::wstring getFieldName() const;
				void setFieldName(const std::wstring &value);



				/// <summary>
				/// Gets or sets the normalization field to apply statistics to.
				/// </summary>
				std::wstring getNormalizationField() const;
				void setNormalizationField(const std::wstring &value);

				/// <summary>
				/// Gets or sets the table that has the data row values to use for statistics.
				/// </summary>
				DataTable *getTable() const;
				void setTable(DataTable *value);

				/// <summary>
				/// Gets or sets the feature scheme to use for coloring and existing break positions
				/// </summary>
				IFeatureScheme *getScheme() const;
				void setScheme(IFeatureScheme *value);

				/// <summary>
				/// Gets or sets the title for the graph
				/// </summary>
				std::wstring getTitle() const;
				void setTitle(const std::wstring &value);

		//		#endregion

		//		#region Events

		//		#endregion

		//		#region Event Handlers





		//		#endregion

		//		#region Protected Methods

				/// <summary>
				/// Clean up any resources being used.
				/// </summary>
				/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
			private:
				void Dispose(bool disposing);



		//		#endregion

				void chkShowStd_CheckedChanged(std::any sender, EventArgs *e);

				void chkShowMean_CheckedChanged(std::any sender, EventArgs *e);

				void nudColumns_ValueChanged(std::any sender, EventArgs *e);

				void chkLog_CheckedChanged(std::any sender, EventArgs *e);

				void StatisticalBreaksDialog_Load(std::any sender, EventArgs *e);

				void cmbInterval_SelectedIndexChanged(std::any sender, EventArgs *e);








			};
		}
	}
}
