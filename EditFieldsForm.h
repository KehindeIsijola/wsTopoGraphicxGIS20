#pragma once
#include "TopoGraphicxGIS.h"

//namespace TopoGraphicxGIS {

	using namespace System;
    using namespace System::Collections::Generic;
   	using namespace System::ComponentModel;
    using namespace System::Linq;
    using namespace System::Diagnostics;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
    using namespace System::IO;
 //   using namespace MapWinGIS;
	/// <summary>
	/// Summary for EditFieldsForm
	/// </summary>
	public ref class EditFieldsForm : public System::Windows::Forms::Form
	{
	public:
        DataTable^ _fields;
        
    public:
        EditFieldsForm(DataTable^ fields, List<String^>^ fielDlist)
        {
            InitializeComponent();

            _fields = fields;
            cmnName->DataPropertyName = "Name";
            cmnType->DataPropertyName = "Type";
            cmnType->DataSource = fielDlist;
           // cmnType->DataSource = Enum::GetValues(typeof(FieldType));
            cmnWidth->DataPropertyName = "Width";
            cmnPrecision->DataPropertyName = "Precision";
            dataGridView1->AutoGenerateColumns = false;
            dataGridView1->DataSource = fields;
        }

        void EditFieldsForm_Shown(Object^ sender, EventArgs^ e)
        {
            dataGridView1->Focus();
         //   if (_fields->Any())
            if (_fields->Columns->Count)
            {
                dataGridView1->CurrentCell = dataGridView1->Rows[0]->Cells[0];
                dataGridView1->BeginEdit(true);
            }
        }

        void dataGridView1_DefaultValuesNeeded(Object^ sender, DataGridViewRowEventArgs^ e)
        {
            e->Row->Cells[0]->Value = "<New field>";
        }

    private:
        void btnClear_Click(Object^ sender, EventArgs^ e)
        {
            _fields->Clear();
        }

    private:
        void btnRemove_Click(Object^ sender, EventArgs^ e)
        {
        DataGridViewRow^ row = dataGridView1->CurrentRow;
            if (row != nullptr)
            {
            _fields->Rows->RemoveAt(row->Index);
            }
        }

    private:
        void dataGridView1_CurrentCellChanged(Object^ sender, EventArgs^ e)
        {
            DataGridViewRow^ row = dataGridView1->CurrentRow;
            btnRemove->Enabled = row != nullptr && !row->IsNewRow;
        }

    private:
        void dataGridView1_CellClick(Object^ sender, DataGridViewCellEventArgs^ e)
        {
            if (e->RowIndex == -1 || e->ColumnIndex == -1) return;
            if ((DataGridViewComboBoxColumn^)dataGridView1->Columns[e->ColumnIndex])
            {
                dataGridView1->BeginEdit(true);
                DataGridViewComboBoxEditingControl^ combo = (DataGridViewComboBoxEditingControl^)dataGridView1->EditingControl;
                // as DataGridViewComboBoxEditingControl);
                if (combo != nullptr)
                    combo->DroppedDown = true;
            }
        }

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~EditFieldsForm()
		{
			if (components)
			{
				delete components;
			}
		}
    private: System::Windows::Forms::DataGridView^  dataGridView1;
    private: System::Windows::Forms::DataGridViewTextBoxColumn^ cmnPrecision;
    private: System::Windows::Forms::DataGridViewTextBoxColumn^ cmnWidth;
    private: System::Windows::Forms::DataGridViewComboBoxColumn^ cmnType;
    private: System::Windows::Forms::DataGridViewTextBoxColumn^ cmnName;
    private: System::Windows::Forms::Button^  btnRemove;
    private: System::Windows::Forms::Button^  btnClear;
    private: System::Windows::Forms::Button^  btnCancel;
    private: System::Windows::Forms::Button^  btnOk;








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
        this->dataGridView1 = (gcnew System::Windows::Forms::DataGridView());
        this->btnRemove = (gcnew System::Windows::Forms::Button());
        this->btnClear = (gcnew System::Windows::Forms::Button());
        this->btnOk = (gcnew System::Windows::Forms::Button());
        this->btnCancel = (gcnew System::Windows::Forms::Button());
        this->cmnName = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
        this->cmnType = (gcnew System::Windows::Forms::DataGridViewComboBoxColumn());
        this->cmnWidth = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
        this->cmnPrecision = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
        (cli::safe_cast<System::ComponentModel::ISupportInitialize^  >(this->dataGridView1))->BeginInit();
        this->SuspendLayout();
        // 
        // dataGridView1
        // 
        this->dataGridView1->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
        this->dataGridView1->Columns->AddRange(gcnew cli::array< System::Windows::Forms::DataGridViewColumn^  >(4) {this->cmnName, 
            this->cmnType, this->cmnWidth, this->cmnPrecision});
        this->dataGridView1->Location = System::Drawing::Point(18, 21);
        this->dataGridView1->Name = L"dataGridView1";
        this->dataGridView1->Size = System::Drawing::Size(475, 279);
        this->dataGridView1->TabIndex = 0;
        this->dataGridView1->DefaultValuesNeeded += gcnew System::Windows::Forms::DataGridViewRowEventHandler(this, &EditFieldsForm::dataGridView1_DefaultValuesNeeded);
        // 
        // btnRemove
        // 
        this->btnRemove->Location = System::Drawing::Point(18, 319);
        this->btnRemove->Name = L"btnRemove";
        this->btnRemove->Size = System::Drawing::Size(75, 23);
        this->btnRemove->TabIndex = 1;
        this->btnRemove->Text = L"Remove";
        this->btnRemove->UseVisualStyleBackColor = true;
        // 
        // btnClear
        // 
        this->btnClear->Location = System::Drawing::Point(115, 319);
        this->btnClear->Name = L"btnClear";
        this->btnClear->Size = System::Drawing::Size(75, 23);
        this->btnClear->TabIndex = 2;
        this->btnClear->Text = L"Clear";
        this->btnClear->UseVisualStyleBackColor = true;
        // 
        // btnOk
        // 
        this->btnOk->Location = System::Drawing::Point(289, 319);
        this->btnOk->Name = L"btnOk";
        this->btnOk->Size = System::Drawing::Size(75, 23);
        this->btnOk->TabIndex = 3;
        this->btnOk->Text = L"Ok";
        this->btnOk->UseVisualStyleBackColor = true;
        // 
        // btnCancel
        // 
        this->btnCancel->Location = System::Drawing::Point(402, 318);
        this->btnCancel->Name = L"btnCancel";
        this->btnCancel->Size = System::Drawing::Size(75, 23);
        this->btnCancel->TabIndex = 4;
        this->btnCancel->Text = L"Cancel";
        this->btnCancel->UseVisualStyleBackColor = true;
        // 
        // cmnName
        // 
        this->cmnName->HeaderText = L"Name";
        this->cmnName->Name = L"cmnName";
        this->cmnName->Width = 150;
        // 
        // cmnType
        // 
        this->cmnType->DisplayStyle = System::Windows::Forms::DataGridViewComboBoxDisplayStyle::ComboBox;
        this->cmnType->HeaderText = L"Field Type";
        this->cmnType->Name = L"cmnType";
        this->cmnType->Resizable = System::Windows::Forms::DataGridViewTriState::True;
        this->cmnType->SortMode = System::Windows::Forms::DataGridViewColumnSortMode::Automatic;
        this->cmnType->Width = 125;
        // 
        // cmnWidth
        // 
        this->cmnWidth->HeaderText = L"Width";
        this->cmnWidth->Name = L"cmnWidth";
        this->cmnWidth->Width = 70;
        // 
        // cmnPrecision
        // 
        this->cmnPrecision->HeaderText = L"Precision";
        this->cmnPrecision->Name = L"cmnPrecision";
        this->cmnPrecision->Width = 70;
        // 
        // EditFieldsForm
        // 
        this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
        this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
        this->ClientSize = System::Drawing::Size(526, 354);
        this->Controls->Add(this->btnCancel);
        this->Controls->Add(this->btnOk);
        this->Controls->Add(this->btnClear);
        this->Controls->Add(this->btnRemove);
        this->Controls->Add(this->dataGridView1);
        this->Name = L"EditFieldsForm";
        this->Text = L"EditFieldsForm";
        this->Shown += gcnew System::EventHandler(this, &EditFieldsForm::EditFieldsForm_Shown);
        (cli::safe_cast<System::ComponentModel::ISupportInitialize^  >(this->dataGridView1))->EndInit();
        this->ResumeLayout(false);

            }
#pragma endregion
};
//}
