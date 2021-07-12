#include "CollectionControl.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Data;
using namespace System::Linq;
using namespace System::Text;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		CollectionControl::CollectionControl()
		{
			InitializeComponent();
			_items = gcnew NamedList<Object^>(); // by default this stores object, but the actual strong type can be changed by setting Items.
		}

		void CollectionControl::InitializeComponent()
		{
			this->lbxItems = gcnew System::Windows::Forms::ListBox();
			this->panel1 = gcnew System::Windows::Forms::Panel();
			this->btnDown = gcnew System::Windows::Forms::Button();
			this->btnUp = gcnew System::Windows::Forms::Button();
			this->btnRemove = gcnew System::Windows::Forms::Button();
			this->btnAdd = gcnew System::Windows::Forms::Button();
			this->panel1->SuspendLayout();
			this->SuspendLayout();
			// 
			// lbxItems
			// 
			this->lbxItems->Dock = System::Windows::Forms::DockStyle::Fill;
			this->lbxItems->FormattingEnabled = true;
			this->lbxItems->Location = gcnew System::Drawing::Point(0, 0);
			this->lbxItems->Name = "lbxItems";
			this->lbxItems->Size = gcnew System::Drawing::Size(141, 225);
			this->lbxItems->TabIndex = 0;
			this->lbxItems->SelectedIndexChanged += gcnew System::EventHandler(this, &CollectionControl::lbxItems_SelectedIndexChanged);
			// 
			// panel1
			// 
			this->panel1->Controls->Add(this->btnDown);
			this->panel1->Controls->Add(this->btnUp);
			this->panel1->Controls->Add(this->btnRemove);
			this->panel1->Controls->Add(this->btnAdd);
			this->panel1->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->panel1->Location = gcnew System::Drawing::Point(0, 226);
			this->panel1->Name = "panel1";
			this->panel1->Size = gcnew System::Drawing::Size(141, 34);
			this->panel1->TabIndex = 1;
			// 
			// btnDown
			// 
			this->btnDown->Image = TopoGraphicxGIS::Images::down;
			this->btnDown->Location = gcnew System::Drawing::Point(106, 4);
			this->btnDown->Name = "btnDown";
			this->btnDown->Size = gcnew System::Drawing::Size(29, 27);
			this->btnDown->TabIndex = 3;
			this->btnDown->UseVisualStyleBackColor = true;
			this->btnDown->Click += gcnew System::EventHandler(this, &CollectionControl::btnDown_Click);
			// 
			// btnUp
			// 
			this->btnUp->Image = TopoGraphicxGIS::Images::up;
			this->btnUp->Location = gcnew System::Drawing::Point(71, 3);
			this->btnUp->Name = "btnUp";
			this->btnUp->Size = gcnew System::Drawing::Size(29, 27);
			this->btnUp->TabIndex = 2;
			this->btnUp->UseVisualStyleBackColor = true;
			this->btnUp->Click += gcnew System::EventHandler(this, &CollectionControl::btnUp_Click);
			// 
			// btnRemove
			// 
			this->btnRemove->Image = TopoGraphicxGIS::Images::mnuLayerClear;
			this->btnRemove->Location = gcnew System::Drawing::Point(38, 4);
			this->btnRemove->Name = "btnRemove";
			this->btnRemove->Size = gcnew System::Drawing::Size(29, 27);
			this->btnRemove->TabIndex = 1;
			this->btnRemove->UseVisualStyleBackColor = true;
			this->btnRemove->Click += gcnew System::EventHandler(this, &CollectionControl::btnRemove_Click);
			// 
			// btnAdd
			// 
			this->btnAdd->Image = TopoGraphicxGIS::Images::mnuLayerAdd;
			this->btnAdd->Location = gcnew System::Drawing::Point(3, 3);
			this->btnAdd->Name = "btnAdd";
			this->btnAdd->Size = gcnew System::Drawing::Size(29, 27);
			this->btnAdd->TabIndex = 0;
			this->btnAdd->UseVisualStyleBackColor = true;
			this->btnAdd->Click += gcnew System::EventHandler(this, &CollectionControl::btnAdd_Click);
			// 
			// CollectionControl
			// 
			this->AutoScaleDimensions = gcnew System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->Controls->Add(this->lbxItems);
			this->Controls->Add(this->panel1);
			this->Name = "CollectionControl";
			this->Size = gcnew System::Drawing::Size(141, 260);
			this->panel1->ResumeLayout(false);
			this->ResumeLayout(false);

		}

		void CollectionControl::lbxItems_SelectedIndexChanged(Object ^sender, EventArgs ^e)
		{
			OnSelectedItemChanged();
		}

		void CollectionControl::OnSelectedItemChanged()
		{
			SelectedItemChanged(this, gcnew EventArgs());
		}

		void CollectionControl::RefreshList()
		{
			lbxItems->SuspendLayout();
			lbxItems->Items->Clear();
			array<String^> ^names = _items->GetNames();
			for each (String ^name in names)
			{
				lbxItems->Items->Insert(0, name);
			}
			lbxItems->ResumeLayout();
		}

		String ^CollectionControl::SelectedName::get()
		{
			if (lbxItems == nullptr)
			{
				return nullptr;
			}
			if (lbxItems->SelectedItem == nullptr)
			{
				return nullptr;
			}
			return lbxItems->SelectedItem.ToString();
		}

		void CollectionControl::SelectedName::set(String ^value)
		{
			if (lbxItems == nullptr)
			{
				return;
			}
			lbxItems->SelectedItem = value;
		}

		Object ^CollectionControl::SelectedObject::get()
		{
			if (lbxItems == nullptr)
			{
				return nullptr;
			}
			if (lbxItems->SelectedItem == nullptr)
			{
				return nullptr;
			}
			if (_items == nullptr)
			{
				return nullptr;
			}
			return _items->GetItem(lbxItems->SelectedItem.ToString());
		}

		void CollectionControl::SelectedObject::set(Object ^value)
		{
			if (lbxItems == nullptr)
			{
				return;
			}
			if (_items == nullptr)
			{
				return;
			}
			String ^name = _items->GetNameOfObject(value);
			lbxItems->SelectedItem = name;
		}

		INamedList ^CollectionControl::ItemNames::get()
		{
			return _items;
		}

		void CollectionControl::ItemNames::set(INamedList ^value)
		{
			_items = value;
			RefreshList();
			if (lbxItems->Items->Count > 0)
			{
				lbxItems->SelectedIndex = 0;
			}
		}

		void CollectionControl::btnAdd_Click(Object ^sender, EventArgs ^e)
		{
			OnAdd();
			RefreshList();
		}

		void CollectionControl::btnDown_Click(Object ^sender, EventArgs ^e)
		{
			if (lbxItems->SelectedItem == nullptr)
			{
				return;
			}
			String ^name = lbxItems->SelectedItem.ToString();
			_items->Demote(name);
			RefreshList();
			lbxItems->SelectedItem = name;
			OnOrderChanged();
		}

		void CollectionControl::btnRemove_Click(Object ^sender, EventArgs ^e)
		{
			String ^name = lbxItems->SelectedItem.ToString();
			int index = lbxItems->SelectedIndex;
			_items->Remove(name);
			RefreshList();
			if (_items->Count == 0)
			{
				lbxItems->SelectedItem = nullptr;
			}
			if (index >= _items->Count)
			{
				index -= 1;
			}
			lbxItems->SelectedIndex = index;
			OnRemoveClick();
		}

		void CollectionControl::btnUp_Click(Object ^sender, EventArgs ^e)
		{
			if (lbxItems->SelectedItem == nullptr)
			{
				return;
			}
			String ^name = lbxItems->SelectedItem.ToString();
			_items->Promote(name);
			RefreshList();
			lbxItems->SelectedItem = name;
			OnOrderChanged();
		}

		void CollectionControl::DisposeObject(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void CollectionControl::OnAdd()
		{
			AddClicked(this, gcnew EventArgs());
			OnListChanged();
		}

		void CollectionControl::OnListChanged()
		{
			ListChanged(this, gcnew EventArgs());
		}

		void CollectionControl::OnRemoveClick()
		{
			RemoveClicked(this, gcnew EventArgs());
			OnListChanged();
		}

		void CollectionControl::OnOrderChanged()
		{
			OrderChanged(this, gcnew EventArgs());
			OnListChanged();
		}
	}
}
