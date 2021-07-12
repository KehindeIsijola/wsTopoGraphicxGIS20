#include "SelectByAttributes.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Data;
using namespace System::Drawing;
using namespace System::Text;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Components;
using namespace System::Collections;
using namespace System::Linq;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		void SelectByAttributes::InitializeComponent()
		{
			this->components = gcnew System::ComponentModel::Container();
			this->lblLayer = gcnew System::Windows::Forms::Label();
			this->cmbLayers = gcnew System::Windows::Forms::ComboBox();
			this->lblMethod = gcnew System::Windows::Forms::Label();
			this->cmbMethod = gcnew System::Windows::Forms::ComboBox();
			this->btnOk = gcnew System::Windows::Forms::Button();
			this->btnApply = gcnew System::Windows::Forms::Button();
			this->ttHelp = gcnew System::Windows::Forms::ToolTip(this->components);
			this->btnClose = gcnew System::Windows::Forms::Button();
			this->sqlQueryControl1 = gcnew TopoGraphicxGIS::Components->SQLQueryControl();
			this->SuspendLayout();
			// 
			// lblLayer
			// 
			this->lblLayer->AutoSize = true;
			this->lblLayer->Location = System::Drawing::Point(12, 15);
			this->lblLayer->Name = "lblLayer";
			this->lblLayer->Size = System::Drawing::Size(36, 13);
			this->lblLayer->TabIndex = 0;
			this->lblLayer->Text = "&Layer:";
			// 
			// cmbLayers
			// 
			this->cmbLayers->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->cmbLayers->FormattingEnabled = true;
			this->cmbLayers->Location = System::Drawing::Point(80, 12);
			this->cmbLayers->Name = "cmbLayers";
			this->cmbLayers->Size = System::Drawing::Size(308, 21);
			this->cmbLayers->TabIndex = 1;
			this->ttHelp->SetToolTip(this->cmbLayers, "Choose a FeatureLayer to modify the selection of");
			this->cmbLayers->SelectedIndexChanged += gcnew System::EventHandler(this, &SelectByAttributes::cmbLayers_SelectedIndexChanged);
			// 
			// lblMethod
			// 
			this->lblMethod->AutoSize = true;
			this->lblMethod->Location = System::Drawing::Point(12, 42);
			this->lblMethod->Name = "lblMethod";
			this->lblMethod->Size = System::Drawing::Size(46, 13);
			this->lblMethod->TabIndex = 2;
			this->lblMethod->Text = "&Method:";
			// 
			// cmbMethod
			// 
			this->cmbMethod->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->cmbMethod->FormattingEnabled = true;
			this->cmbMethod->Items->AddRange(gcnew array<System::Object^>(4) {"Create a new selection", "Append to the exsiting selection", "Remove from the existing selection", "Select from the existing selection"});
			this->cmbMethod->Location = System::Drawing::Point(80, 39);
			this->cmbMethod->Name = "cmbMethod";
			this->cmbMethod->Size = System::Drawing::Size(308, 21);
			this->cmbMethod->TabIndex = 3;
			this->ttHelp->SetToolTip(this->cmbMethod, "Choose a method of altering the attributes");
			// 
			// btnOk
			// 
			this->btnOk->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnOk->Location = System::Drawing::Point(151, 410);
			this->btnOk->Name = "btnOk";
			this->btnOk->Size = System::Drawing::Size(75, 23);
			this->btnOk->TabIndex = 5;
			this->btnOk->Text = "OK";
			this->btnOk->UseVisualStyleBackColor = true;
			this->btnOk->Click += gcnew System::EventHandler(this, &SelectByAttributes::btnOk_Click);
			// 
			// btnApply
			// 
			this->btnApply->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnApply->Location = System::Drawing::Point(313, 410);
			this->btnApply->Name = "btnApply";
			this->btnApply->Size = System::Drawing::Size(75, 23);
			this->btnApply->TabIndex = 7;
			this->btnApply->Text = "&Apply";
			this->btnApply->UseVisualStyleBackColor = true;
			this->btnApply->Click += gcnew System::EventHandler(this, &SelectByAttributes::btnApply_Click);
			// 
			// btnClose
			// 
			this->btnClose->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnClose->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnClose->Location = System::Drawing::Point(232, 410);
			this->btnClose->Name = "btnClose";
			this->btnClose->Size = System::Drawing::Size(75, 23);
			this->btnClose->TabIndex = 6;
			this->btnClose->Text = "Close";
			this->btnClose->UseVisualStyleBackColor = true;
			this->btnClose->Click += gcnew System::EventHandler(this, &SelectByAttributes::btnClose_Click);
			// 
			// sqlQueryControl1
			// 
			this->sqlQueryControl1->ExpressionText = "";
			this->sqlQueryControl1->Location = System::Drawing::Point(15, 66);
			this->sqlQueryControl1->Name = "sqlQueryControl1";
			this->sqlQueryControl1->Size = System::Drawing::Size(368, 338);
			this->sqlQueryControl1->TabIndex = 4;
			this->sqlQueryControl1->Table = nullptr;
			// 
			// SelectByAttributes
			// 
			this->AcceptButton = this->btnOk;
			this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->CancelButton = this->btnClose;
			this->ClientSize = System::Drawing::Size(400, 445);
			this->Controls->Add(this->sqlQueryControl1);
			this->Controls->Add(this->btnClose);
			this->Controls->Add(this->btnApply);
			this->Controls->Add(this->btnOk);
			this->Controls->Add(this->cmbMethod);
			this->Controls->Add(this->lblMethod);
			this->Controls->Add(this->cmbLayers);
			this->Controls->Add(this->lblLayer);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->HelpButton = true;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->MinimumSize = System::Drawing::Size(355, 465);
			this->Name = "SelectByAttributes";
			this->ShowIcon = false;
			this->Text = "Select By Attributes";
			this->ResumeLayout(false);
			this->PerformLayout();

		}

		SelectByAttributes::SelectByAttributes()
		{
			InitializeComponent();
			Configure();
		}

		SelectByAttributes::SelectByAttributes(IFrame ^mapFrame)
		{
			_mapFrame = mapFrame;
			InitializeComponent();
			Configure();
		}

		void SelectByAttributes::Configure()
		{
			DataTable ^dt = gcnew DataTable();
			dt->Columns->Add("Name", String::typeid);
			dt->Columns->Add("Value", IFeatureLayer::typeid);

			for each (ILayer ^layer in _mapFrame->Layers)
			{
				IFeatureLayer ^fl = dynamic_cast<IFeatureLayer^>(layer);
				if (fl != nullptr)
				{
					DataRow ^dr = dt->NewRow();
					dr["Name"] = fl->LegendText;
					dr["Value"] = fl;
					dt->Rows->Add(dr);
				}
			}
			cmbLayers->DataSource = dt;
			cmbLayers->DisplayMember = "Name";
			cmbLayers->ValueMember = "Value";
			cmbMethod->SelectedIndex = 0;
			if (cmbLayers->Items->Count > 0)
			{
				cmbLayers->SelectedIndex = 0;
			}


		}

		IFrame ^SelectByAttributes::MapFrame::get()
		{
			return _mapFrame;
		}

		void SelectByAttributes::MapFrame::set(IFrame ^value)
		{
			_mapFrame = value;
			Configure();
		}

		void SelectByAttributes::DisposeObject(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void SelectByAttributes::cmbLayers_SelectedIndexChanged(Object ^sender, EventArgs ^e)
		{
			DataRowView ^drv = dynamic_cast<DataRowView^>(cmbLayers->SelectedValue);
			if (drv != nullptr)
			{
				_activeLayer = dynamic_cast<IFeatureLayer^>(drv->Row["Value"]);
			}
			else
			{
				_activeLayer = dynamic_cast<IFeatureLayer^>(cmbLayers->SelectedValue);
			}
			if (_activeLayer != nullptr)
			{
				sqlQueryControl1->Table = _activeLayer->DataSet->DataTable;
			}
		}

		void SelectByAttributes::btnApply_Click(Object ^sender, EventArgs ^e)
		{
			ApplyFilter();
		}

		void SelectByAttributes::ApplyFilter()
		{
			String ^filter = sqlQueryControl1->ExpressionText;
			if (_activeLayer != nullptr)
			{
				try
				{
					_activeLayer->SelectByAttribute(filter, GetSelectMode());
				}
				catch (...)
				{
					MessageBox::Show("There was an error attempty to apply this expression.");
				}
			}
		}

		ModifySelectionModes ^SelectByAttributes::GetSelectMode()
		{
			switch (cmbMethod->SelectedIndex)
			{
				case 0:
					return ModifySelectionModes->Replace;
				case 1:
					return ModifySelectionModes->Append;
				case 2:
					return ModifySelectionModes::Subtract;
				case 3:
					return ModifySelectionModes::SelectFrom;
			}
			return ModifySelectionModes->Replace;
		}

		void SelectByAttributes::btnOk_Click(Object ^sender, EventArgs ^e)
		{
			ApplyFilter();
			Close();
		}

		void SelectByAttributes::btnClose_Click(Object ^sender, EventArgs ^e)
		{
			Close();
		}
	}
}
