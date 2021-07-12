#include "DirectoryView.h"
#include "DirectoryItem.h"
#include "FileItem.h"
#include "ItemTypes.h"
#include "SelectEventArgs.h"
#include "FolderItem.h"
#include "NavigateEventArgs.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::IO;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		DirectoryView::DirectoryView()
		{

			_items = gcnew List<DirectoryItem^>();
			InitializeComponent();
		}

		DirectoryItem ^DirectoryView::SelectedItem::get()
		{
			return _selectedItem;
		}

		void DirectoryView::SelectedItem::set(DirectoryItem ^value)
		{
			_selectedItem = value;
			Invalidate();
		}

		String ^DirectoryView::Directory::get()
		{
			return _directory;
		}

		void DirectoryView::Directory::set(String ^value)
		{
			_directory = value;
			UpdateContent();
		}

		List<DirectoryItem^> ^DirectoryView::Items::get()
		{
			return _items;
		}

		void DirectoryView::Items::set(List<DirectoryItem^> ^value)
		{
			_items = value;
		}

		void DirectoryView::OnInitialize(PaintEventArgs ^e)
		{
			UpdateContent();

			// translate into document coordinates
			System::Drawing::Drawing2D::Matrix ^oldMat = e->Graphics.Transform;
			System::Drawing::Drawing2D::Matrix ^mat = gcnew System::Drawing::Drawing2D::Matrix();
			e->Graphics->Transform = mat;
			for each (DirectoryItem ^item in _items)
			{
				if (ControlRectangle->IntersectsWith(item->Bounds))
				{
					item->Draw(e);
				}
			}
			e->Graphics->Transform = oldMat;
			ScrollingControl::OnInitialize(e);
		}

		void DirectoryView::OnMouseDown(MouseEventArgs ^e)
		{

			for each (DirectoryItem ^di in _items)
			{
				if (di->Bounds->Contains(e->Location))
				{
					di->IsSelected = true;
					RefreshItem(di);
					Invalidate(DocumentToClient(di->Bounds));
				}
			}

			ScrollingControl::OnMouseDown(e);
		}

		void DirectoryView::RefreshItem(DirectoryItem ^item)
		{
			Graphics ^g = Graphics::FromImage(Page);
			Brush ^b = gcnew SolidBrush(item->BackColor);
			g->FillRectangle(b, DocumentToClient(item->Bounds));
			delete b;

			// first translate into document coordinates
			System::Drawing::Drawing2D::Matrix ^mat = gcnew System::Drawing::Drawing2D::Matrix();
			mat->Translate(ClientRectangle::X, ClientRectangle::Y);
			g->Transform = mat;

			item->Draw(gcnew PaintEventArgs(g, item->Bounds));

			delete g;

		}

		Font ^DirectoryView::Font::get()
		{
			return ScrollingControl::Font;
		}

		void DirectoryView::Font::set(Font ^value)
		{
			ScrollingControl::Font = value;
			UpdateContent();
		}

		void DirectoryView::InitializeComponent()
		{


		}

		void DirectoryView::Clear()
		{
			if (_items != nullptr)
			{
				_items->Clear();
			}
		}

		void DirectoryView::UpdateContent()
		{
			if (Controls == nullptr)
			{
				return;
			}
			SuspendLayout();
			int tp = 1;
			Clear();

			Graphics ^g = this->CreateGraphics();
			SizeF ^fontSize = g->MeasureString("TEST", Font);
			int fontHeight = safe_cast<int>(fontSize->Height + 4);
			if (fontHeight < 20)
			{
				fontHeight = 20;
			}
			AddFolders(tp, fontHeight);

			AddFiles(tp, fontHeight);
			if (tp < fontHeight * _items->Count)
			{
				tp = fontHeight * _items->Count;
			}
			DocumentRectangle = gcnew Rectangle(DocumentRectangle->X, DocumentRectangle->Y, ClientRectangle->Width, tp);
			ResetScroll();
			ResumeLayout(false);

		}

		void DirectoryView::AddFiles(int %tp, int fontHeight)
		{
			if (_directory == nullptr)
			{
				return;
			}
			array<String^> ^files = System::IO::Directory::GetFiles(_directory);

			for each (String ^file in files)
			{
				FileItem ^fi = gcnew FileItem(file);
				if (fi->ItemType != ItemTypes::Custom)
				{
					fi->Top = tp;
					fi->Font = Font;
					fi->Height = fontHeight;
					//fi.Navigate += new EventHandler<NavigateEventArgs>(item_Navigate);
					//fi.SelectChanged += new EventHandler<SelectEventArgs>(item_SelectChanged);
					_items->Add(fi);
					tp += fontHeight;
				}
			}

		}

		void DirectoryView::item_SelectChanged(Object ^sender, SelectEventArgs ^e)
		{
			if (_ignoreSelectChanged)
			{
				return;
			}

			DirectoryItem ^di = dynamic_cast<DirectoryItem^>(sender);
			if (di == nullptr)
			{
				return;
			}

			if ((e->Modifiers & Keys->Control) == Keys->Control && (e->Modifiers & Keys->Shift) != Keys->Shift)
			{
				if (_selectedItem != nullptr)
				{
					_selectedItem->IsOutlined = false;
				}
				_selectionStart = di;
				_selectedItem = di;
				_selectedItem->IsOutlined = true;
				Invalidate();
				return;
			}
			_ignoreSelectChanged = true;


			if (((e->Modifiers & Keys->Shift) == Keys->Shift) && ((e->Modifiers & Keys->Control) != Keys->Control))
			{
				ClearSelection();
				_selectedItem->IsOutlined = false;
				int iOld;
				if (_selectionStart != nullptr)
				{
					iOld = _items->IndexOf(_selectionStart);
				}
				else
				{
					_selectionStart = _items[0];
					iOld = 0;
				}
				int iNew = _items->IndexOf(di);

				int start = Math::Min(iOld, iNew);
				int end = Math::Max(iOld, iNew);

				for (int i = start; i <= end; i++)
				{
					_items[i]->IsSelected = true;
				}
				_selectionStart->IsOutlined = false;


			}

			// With no control keys or both.
			if ((((e->Modifiers & Keys->Shift) == Keys->Shift) && ((e->Modifiers & Keys->Control) == Keys->Control)) || (((e->Modifiers & Keys->Shift) != Keys->Shift) && ((e->Modifiers & Keys->Control) != Keys->Control)))
			{
				if (_selectedItem != nullptr)
				{
					_selectedItem->IsOutlined = false;
				}
				ClearSelection();
				di->IsSelected = true;
				_selectionStart = di;
				di->IsOutlined = true;
			}
			_selectedItem = di;
			di->IsOutlined = true;
			Invalidate();

			_ignoreSelectChanged = false;
		}

		void DirectoryView::ClearSelection()
		{
			for each (DirectoryItem ^di in _items)
			{
				di->IsSelected = false;
			}
		}

		void DirectoryView::AddFolders(int %tp, int fontHeight)
		{
			if (_directory == nullptr)
			{
				return;
			}
			String ^temp = _directory->Trim(System::IO::Path::DirectorySeparatorChar);
			array<String^> ^currentDirectoryParts = temp->Split(System::IO::Path::DirectorySeparatorChar);

			if (currentDirectoryParts->Length > 1)
			{
				if (_directory != nullptr)
				{
					DirectoryInfo ^parent = System::IO::Directory::GetParent(_directory);
					if (parent != nullptr)
					{
						FolderItem ^up = gcnew FolderItem(parent->FullName);

						up->Text = "..";
						up->Font = this->Font;
						up->Top = tp;
						up->Height = fontHeight;
						_items->Add(up);

					}

				}
				tp += fontHeight;
			}

			if (_directory != nullptr)
			{
				array<String^> ^subDirs = System::IO::Directory::GetDirectories(_directory);
				if (_items == nullptr)
				{
					_items = gcnew List<DirectoryItem^>();
				}
				for each (String ^dir in subDirs)
				{
					FolderItem ^di = gcnew FolderItem(dir);
					di->Font = this->Font;
					di->Top = tp;
					di->Height = fontHeight;
					//di.Navigate += new EventHandler<NavigateEventArgs>(item_Navigate);
					//di.SelectChanged += new EventHandler<SelectEventArgs>(item_SelectChanged);
					_items->Add(di);
					tp += fontHeight;
				}
			}
		}

		void DirectoryView::item_Navigate(Object ^sender, NavigateEventArgs ^e)
		{
			_directory = e->Path;
			UpdateContent();
			Invalidate();
		}
	}
}
