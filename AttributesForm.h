#pragma once
#include "TopoGraphicxGIS.h"
#include "TopoGraphicxGISView.h"

//namespace TopoGraphicxGIS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
    using namespace MapWinGIS;

	/// <summary>
	/// Summary for AttributesForm
	/// </summary>
	public ref class AttributesForm : public System::Windows::Forms::Form
	{
    private: 
        IShapefilePtr _sf;
    private: 
        MapWinGIS::IOgrLayerPtr layer;
		_sf.CreateInstance(__uuidof(Shapefile));
		layer.CreateInstance(__uuidof(Layer));
    private: /*readonly*/ int _shapeIndex;
    private: /*readonly*/ int _layerHandle;

    public:
        AttributesForm(IShapefilePtr sf, long shapeIndex, long layerHandle)
        {
            _sf = sf;
            _shapeIndex = shapeIndex;
            _layerHandle = layerHandle;
            InitializeComponent();
            Populate();

            this->Shown += gcnew System::EventHandler(this, &AttributesForm::AttributesForm_Shown);
        }
/*
		AttributesForm(void)
		{
			InitializeComponent();
			//
			//TODO: Add the constructor code here
			//
		}
        */
	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~AttributesForm()
		{
			if (components)
			{
				delete components;
			}
		}


    public:
        void AttributesForm_Shown(Object^ sender, EventArgs^ e)
        {
            if (!_sf->InteractiveEditing)
            {
                btnOk->Focus();
            }
            else
            {
                auto box = dynamic_cast<TextBox^>(WinApi::GetFocusedControl());
		        if (box != nullptr)
		        {
			        box->SelectAll();
		        }
           }
        }


    private: System::Windows::Forms::FlowLayoutPanel^  flowLayoutPanel1;
    private: System::Windows::Forms::TableLayoutPanel^  tableLayoutPanel1;
    private: System::Windows::Forms::Button^ btnCancel;
    private: System::Windows::Forms::Button^ btnOk;
    private: System::Windows::Forms::Panel^ panel1;
    protected: 

	private:
		/// <summary>
		/// Required designer variable.
		/// </summary>
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
        this->tableLayoutPanel1 = (gcnew System::Windows::Forms::TableLayoutPanel());
        this->flowLayoutPanel1 = (gcnew System::Windows::Forms::FlowLayoutPanel());
        this->btnCancel = (gcnew System::Windows::Forms::Button());
        this->btnOk = (gcnew System::Windows::Forms::Button());
        this->panel1 = (gcnew System::Windows::Forms::Panel());
        this->flowLayoutPanel1->SuspendLayout();
        this->SuspendLayout();
        // 
        // tableLayoutPanel1
        // 
        this->tableLayoutPanel1->AutoScroll = true;
        this->tableLayoutPanel1->AutoSize = true;
        this->tableLayoutPanel1->BackColor = System::Drawing::Color::White;
        this->tableLayoutPanel1->ColumnCount = 3;
        this->tableLayoutPanel1->ColumnStyles->Add((gcnew System::Windows::Forms::ColumnStyle()));
        this->tableLayoutPanel1->ColumnStyles->Add((gcnew System::Windows::Forms::ColumnStyle(System::Windows::Forms::SizeType::Percent, 
            100)));
        this->tableLayoutPanel1->ColumnStyles->Add((gcnew System::Windows::Forms::ColumnStyle()));
        this->tableLayoutPanel1->Dock = System::Windows::Forms::DockStyle::Fill;
        this->tableLayoutPanel1->Location = System::Drawing::Point(0, 14);
        this->tableLayoutPanel1->Margin = System::Windows::Forms::Padding(0);
        this->tableLayoutPanel1->Name = L"tableLayoutPanel1";
        this->tableLayoutPanel1->Padding = System::Windows::Forms::Padding(15, 0, 15, 0);
        this->tableLayoutPanel1->RowCount = 1;
        this->tableLayoutPanel1->RowStyles->Add((gcnew System::Windows::Forms::RowStyle(System::Windows::Forms::SizeType::Percent, 100)));
        this->tableLayoutPanel1->Size = System::Drawing::Size(444, 135);
        this->tableLayoutPanel1->TabIndex = 5;
        // 
        // flowLayoutPanel1
        // 
        this->flowLayoutPanel1->AutoSize = true;
        this->flowLayoutPanel1->AutoSizeMode = System::Windows::Forms::AutoSizeMode::GrowAndShrink;
        this->flowLayoutPanel1->BackColor = System::Drawing::Color::White;
        this->flowLayoutPanel1->Controls->Add(this->btnCancel);
        this->flowLayoutPanel1->Controls->Add(this->btnOk);
        this->flowLayoutPanel1->Dock = System::Windows::Forms::DockStyle::Bottom;
        this->flowLayoutPanel1->FlowDirection = System::Windows::Forms::FlowDirection::RightToLeft;
        this->flowLayoutPanel1->Location = System::Drawing::Point(0, 149);
        this->flowLayoutPanel1->Name = L"flowLayoutPanel1";
        this->flowLayoutPanel1->Padding = System::Windows::Forms::Padding(5);
        this->flowLayoutPanel1->Size = System::Drawing::Size(444, 39);
        this->flowLayoutPanel1->TabIndex = 6;
        // 
        // btnCancel
        // 
        this->btnCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
        this->btnCancel->Location = System::Drawing::Point(356, 8);
        this->btnCancel->Name = L"btnCancel";
        this->btnCancel->Size = System::Drawing::Size(75, 23);
        this->btnCancel->TabIndex = 1;
        this->btnCancel->Text = L"Cancel";
        this->btnCancel->UseVisualStyleBackColor = true;
        // 
        // btnOk
        // 
        this->btnOk->Location = System::Drawing::Point(275, 8);
        this->btnOk->Name = L"btnOk";
        this->btnOk->Size = System::Drawing::Size(75, 23);
        this->btnOk->TabIndex = 0;
        this->btnOk->Text = L"Ok";
        this->btnOk->UseVisualStyleBackColor = true;
        this->btnOk->Click += gcnew System::EventHandler(this, &AttributesForm::btnOk_Click);
        // 
        // panel1
        // 
        this->panel1->BackColor = System::Drawing::Color::White;
        this->panel1->Dock = System::Windows::Forms::DockStyle::Top;
        this->panel1->Location = System::Drawing::Point(0, 0);
        this->panel1->Name = L"panel1";
        this->panel1->Size = System::Drawing::Size(444, 14);
        this->panel1->TabIndex = 7;
        // 
        // AttributesForm
        // 
        this->AcceptButton = this->btnOk;
        this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
        this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
        this->AutoSize = true;
        this->AutoSizeMode = System::Windows::Forms::AutoSizeMode::GrowAndShrink;
        this->BackColor = System::Drawing::SystemColors::Control;
        this->CancelButton = this->btnCancel;
        this->ClientSize = System::Drawing::Size(444, 188);
        this->Controls->Add(this->tableLayoutPanel1);
        this->Controls->Add(this->panel1);
        this->Controls->Add(this->flowLayoutPanel1);
        this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedToolWindow;
        this->Location = System::Drawing::Point(0, 149);
        this->MaximizeBox = false;
        this->MaximumSize = System::Drawing::Size(1000, 500);
        this->MinimizeBox = false;
        this->Name = L"AttributesForm";
        this->ShowInTaskbar = false;
        this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
        this->Text = L"Shape Attributes";
        this->flowLayoutPanel1->ResumeLayout(false);
        this->ResumeLayout(false);
        this->PerformLayout();

            }
#pragma endregion
    private: System::Void btnOk_Click(System::Object^  sender, System::EventArgs^  e) {            
                 if (Save())
                     DialogResult = System::Windows::Forms::DialogResult::OK;
                 }
    private: property IOgrLayerPtr OgrFidName
        {
            IOgrLayerPtr get()
            {
                
                IOgrLayerPtr layer = m_map.get_OgrLayer(_layerHandle);
                if (layer == nullptr) return "";
                return layer->FIDColumnName;
            }
        }

    private: void Populate()
        {
            this->tableLayoutPanel1->SuspendLayout();

            bool editing = _sf->InteractiveEditing;

            this->tableLayoutPanel1->RowStyles->Clear();
            this->tableLayoutPanel1->ColumnStyles->Clear();

            this->tableLayoutPanel1->AutoSizeMode = System::Windows::Forms::AutoSizeMode::GrowAndShrink;
            this->tableLayoutPanel1->AutoSize = true;
            
            this->tableLayoutPanel1->RowCount = _sf->NumFields;
            this->tableLayoutPanel1->RowStyles->Add((gcnew System::Windows::Forms::RowStyle(System::Windows::Forms::SizeType::AutoSize)));

            double maxRows = 15.0;
            int columCount = (int)Math::Ceiling(_sf->NumFields / maxRows);
            tableLayoutPanel1->ColumnCount = columCount*3;
            for (int n = 0; n < columCount; n++)
            {
                this->tableLayoutPanel1->ColumnStyles->Add(gcnew System::Windows::Forms::ColumnStyle());
                this->tableLayoutPanel1->ColumnStyles->Add((gcnew System::Windows::Forms::ColumnStyle(System::Windows::Forms::SizeType::Percent, 
            100)));
                this->tableLayoutPanel1->ColumnStyles->Add(gcnew System::Windows::Forms::ColumnStyle());
            }
            
            int padding = editing ? 5 : 0;

            for (int i = 0; i < _sf->NumFields; i++)
            {
                int cmnIndex = (int)(Math::Floor(i / maxRows) * 3);
                int rowIndex = i % (int)maxRows;

                String^ name = _sf->Field[i]->Name;//->ToUpper();
                FieldType fieldType = _sf->Field[i]->Type;

                System::Windows::Forms::Label^ lbl = gcnew System::Windows::Forms::Label();
                lbl->Text = name;
                lbl->Dock = System::Windows::Forms::DockStyle::Fill;
                lbl->TextAlign = System::Drawing::ContentAlignment::MiddleLeft;
                lbl->AutoSize = true;
                lbl->Padding = System::Windows::Forms::Padding(5);
                lbl->BackColor = System::Drawing::Color::White;
                this->tableLayoutPanel1->Controls->Add(lbl, cmnIndex, rowIndex);

                lbl = gcnew System::Windows::Forms::Label();
                lbl->Text = editing ? GetShortFieldType(fieldType) : "";
                lbl->Dock = System::Windows::Forms::DockStyle::Fill;
                lbl->TextAlign = System::Drawing::ContentAlignment::MiddleLeft;
                lbl->AutoSize = true;
                lbl->Padding = System::Windows::Forms::Padding(0, padding, 0, padding);
                this->tableLayoutPanel1->Controls->Add(lbl, cmnIndex + 2, rowIndex);
                VARIANT Val;
                HRESULT hResult = _sf->get_CellValue((long)i, (long)_shapeIndex, &Val);
                CString s(Val.bstrVal);
           //     Object^ value = _sf->get_CellValue[i, _shapeIndex] ?? GetDefaultValue(fieldType);
                String^ value;
                if(!s.IsEmpty())
                     value = gcnew String(s);
                else 
                    value = GetDefaultValue(fieldType);

                TextBox^ control = gcnew TextBox();
                control->ReadOnly = !editing;
                control->Text = value->ToString();
                control->Dock = System::Windows::Forms::DockStyle::Fill;
                control->Padding = System::Windows::Forms::Padding(padding);
                control->Tag = i;
                this->tableLayoutPanel1->Controls->Add(control, cmnIndex + 1, rowIndex);
                String^ ogr = gcnew String(OgrFidName->GetName());
                control->Enabled = name->ToLower() != "mwshapeid" && name->ToLower() != ogr->ToLower();
            }
            this->tableLayoutPanel1->ResumeLayout();
        }

    private: String^ GetDefaultValue(FieldType type)
        {
            switch (type)
            {
                case FieldType::INTEGER_FIELD:
                    return L"0";
                case FieldType::DOUBLE_FIELD:
                    return L"0.0";
                case FieldType::STRING_FIELD:
                default:
                    return L"";
            }
        }

    private: String^ GetShortFieldType(FieldType type)
        {
            switch (type)
            {
                case FieldType::INTEGER_FIELD:
                    return L"i";
                case FieldType::DOUBLE_FIELD:
                    return L"d";
                case FieldType::STRING_FIELD:
                default:
                    return L"s";
            }
        }

        private:
        bool Save()
        {
       // IEnumerable^ list = tableLayoutPanel1->Controls->OfType<TextBox>();
            auto list = tableLayoutPanel1->Controls->OfType<TextBox^>();
            for each (TextBox^ txt in list)
            {
                if (!txt->Enabled) continue;

                int fieldIndex = (int)txt->Tag;
                IFieldPtr fld;
                fld.CreateInstance(__uuidof(Field));
                fld = _sf->Field[fieldIndex];

                switch (fld->Type)
                {
                    case FieldType::STRING_FIELD:
                        {
                            _sf->EditCellValue(fieldIndex, _shapeIndex, txt->Text);
                            break;
                        }
                    case FieldType::INTEGER_FIELD:
                        {
                            int val;
                            if (!Int32::TryParse(txt->Text, out val))
                            {
                                txt->Focus();
                                CString s(txt->Text);
                                AfxMessageBox("Failed to parse integer value: " + s);
                                return false;
                            }
                            _sf->EditCellValue(fieldIndex, _shapeIndex, val);
                            break;
                        }
                    case FieldType::DOUBLE_FIELD:
                        {
                            double val;
                            if (!Double::TryParse(txt->Text, out val))
                            {
                                txt->Focus();
                                CString s(txt->Text);
                                AfxMessageBox("Failed to parse integer value: " + s);
                                return false;
                            }
                            _sf->EditCellValue(fieldIndex, _shapeIndex, val);
                            break;
                        }
                }
            }
            return true;
        }


};
//}
