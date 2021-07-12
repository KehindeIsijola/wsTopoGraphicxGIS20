#include "GisToolbox.h"
#include "../Properties/Resources.Designer.h"
#include "GisToolboxGroups.h"
#include "GisTool.h"
#include "GisToolboxGroup.h"

namespace MapWindow
{
	namespace Controls
	{
		namespace GisToolbox
		{
			using namespace MapWindow::Interfaces;

			GisToolbox::GisToolbox()
			{
				this->setBorderStyle(getBorderStyle()::FixedSingle);

				m_tree = new TreeView();
				m_tree->BorderStyle = System::Windows::Forms::BorderStyle::None;
				m_tree->Dock = System::Windows::Forms::DockStyle::Fill;
				this->getPanel1()->Controls->Add(m_tree);

				m_textbox = new RichTextBox();
				m_textbox->BorderStyle = System::Windows::Forms::BorderStyle::None;
				m_textbox->Dock = System::Windows::Forms::DockStyle::Fill;
				m_textbox->ScrollBars = System::Windows::Forms::RichTextBoxScrollBars::None;
				m_textbox->BackColor = Color::FromKnownColor(KnownColor::Control);
				m_textbox->ReadOnly = true;
				m_textbox->Text = L"No tool is selected.";
				this->getPanel2()->Controls->Add(m_textbox);

				this->setPanel1MinSize(0);
				this->setPanel2MinSize(0);
				this->setOrientation(getOrientation()::Horizontal);
				this->setSplitterDistance(FloatingPointToInteger::ToInt32(static_cast<double>(this->getHeight()) * 0.9));

				this->InitImageList();

				// adding event handlers
				m_tree->BeforeExpand += m_GeoprocessingTree_BeforeExpand;
				m_tree->BeforeCollapse += m_GeoprocessingTree_BeforeCollapse;
				m_tree->AfterSelect += m_GeoprocessingTree_AfterSelect;
				m_tree->NodeMouseDoubleClick += m_tree_NodeMouseDoubleClick;
				this->ToolSelected->addListener(L"GisToolbox_ToolSelected", [&] (IGisTool tool, bool handled) {GisToolbox_ToolSelected(tool, handled);});
				this->GroupSelected->addListener(L"GisToolbox_GroupSelected", [&] (IGisToolboxGroup group, bool handled) {GisToolbox_GroupSelected(group, handled);});
			}

			void GisToolbox::GisToolbox_GroupSelected(IGisToolboxGroup *group, bool &handled)
			{
				this->m_textbox->Clear();
				this->m_textbox->Text = group->getName() + L"\r\n" + L"\r\n" + group->getDescription();
				this->m_textbox->Select(0, group->getName().length());
				this->m_textbox->SelectionFont = new Font(this->getFont(), FontStyle::Bold);
				handled = true;
			}

			void GisToolbox::GisToolbox_ToolSelected(IGisTool *tool, bool &handled)
			{
				this->m_textbox->Clear();
				this->m_textbox->Text = tool->getName() + L"\r\n" + L"\r\n" + tool->getDescription();
				if (tool->getName().length() > 0)
				{
					this->m_textbox->Select(0, tool->getName().length());
					this->m_textbox->SelectionFont = new Font(this->getFont(), FontStyle::Bold);
				}
				handled = true;
			}

			void GisToolbox::InitImageList()
			{
				ImageList *imageList = new ImageList();
				imageList->ColorDepth = ColorDepth::Depth32Bit;

				Bitmap *bmp = new Bitmap(MapWindow::Controls::Properties::Resources::getfolder(), Size(16, 16));
				imageList->Images->Add(bmp);

				bmp = new Bitmap(MapWindow::Controls::Properties::Resources::getfolder_open(), Size(16, 16));
				imageList->Images->Add(bmp);

				bmp = new Bitmap(MapWindow::Controls::Properties::Resources::gettool(), Size(16, 16));
				imageList->Images->Add(bmp);

				m_tree->ImageList = imageList;
			}

			void GisToolbox::FireToolClicked(IGisTool *tool, bool &handled)
			{
				if (this->ToolClicked != nullptr)
				{
					for (auto listener : ToolClicked->listeners())
					{
						listener(tool, handled);
					}
				}
			}

			void GisToolbox::FireToolSelected(IGisTool *tool, bool &handled)
			{
				if (this->ToolSelected != nullptr)
				{
					for (auto listener : ToolSelected->listeners())
					{
						listener(tool, handled);
					}
				}
			}

			void GisToolbox::FireGroupSelected(IGisToolboxGroup *group, bool &handled)
			{
				if (this->GroupSelected != nullptr)
				{
					for (auto listener : GroupSelected->listeners())
					{
						listener(group, handled);
					}
				}
			}

			IGisToolboxGroups *GisToolbox::getGroups() const
			{
				return new GisToolboxGroups(m_tree->Nodes);
			}

			std::vector<IGisTool*> GisToolbox::getTools() const
			{
				throw NotImplementedException();
			}

			IGisTool *GisToolbox::CreateTool(const std::wstring &name, const std::wstring &key)
			{
				GisTool *tool = new GisTool(name, key, L"");
				return tool;
			}

			IGisToolboxGroup *GisToolbox::CreateGroup(const std::wstring &name, const std::wstring &description)
			{
				return new GisToolboxGroup(name, description);
			}

			void GisToolbox::ExpandGroups(int level)
			{
				expandGroups(this->getGroups(), level);
			}

			void GisToolbox::expandGroups(IGisToolboxGroups *groups, int level)
			{
				for (auto group : this->getGroups())
				{
					group->setExpanded(true);
					level--;
					if (level > 0)
					{
						expandGroups(group->getSubGroups(), level);
					}
				}
			}

			void GisToolbox::m_GeoprocessingTree_BeforeCollapse(std::any sender, System::Windows::Forms::TreeViewCancelEventArgs *e)
			{
				if ((e->Node != nullptr))
				{
					if (e->Node->ImageIndex == ICON_FOLDER_OPEN)
					{
						e->Node->ImageIndex = ICON_FOLDER;
						e->Node->SelectedImageIndex = ICON_FOLDER;
					}
				}
			}

			void GisToolbox::m_GeoprocessingTree_BeforeExpand(std::any sender, System::Windows::Forms::TreeViewCancelEventArgs *e)
			{
				if ((e->Node != nullptr))
				{
					if (e->Node->ImageIndex == ICON_FOLDER)
					{
						e->Node->ImageIndex = ICON_FOLDER_OPEN;
						e->Node->SelectedImageIndex = ICON_FOLDER_OPEN;
					}
				}
			}

			void GisToolbox::m_GeoprocessingTree_AfterSelect(std::any sender, System::Windows::Forms::TreeViewEventArgs *e)
			{
				if ((e->Node != nullptr))
				{
					e->Node->SelectedImageIndex = e->Node->ImageIndex;
					if ((e->Node->Tag != nullptr))
					{
						bool handled = false;
						if (e->Node->ImageIndex == ICON_TOOL)
						{
							IGisTool *tool = dynamic_cast<IGisTool*>(e->Node->Tag);
							if (tool != nullptr)
							{
								FireToolSelected(tool, handled);
							}
						}
						else
						{
							// assume that it is a folder
							IGisToolboxGroup *group = dynamic_cast<IGisToolboxGroup*>(e->Node->Tag);
							if (group != nullptr)
							{
								FireGroupSelected(group, handled);
							}
						}
					}
				}
			}

			void GisToolbox::m_tree_NodeMouseDoubleClick(std::any sender, TreeNodeMouseClickEventArgs *e)
			{
				if (e->Node != nullptr && e->Node->Tag != nullptr)
				{
					if (e->Node->ImageIndex == ICON_TOOL)
					{
						bool handled = false;
						IGisTool *tool = dynamic_cast<IGisTool*>(e->Node->Tag);
						if (tool != nullptr)
						{
							FireToolClicked(tool, handled);
						}
					}
				}
			}
		}
	}
}
