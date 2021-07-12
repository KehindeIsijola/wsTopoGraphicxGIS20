#include "TileSettings.h"
#include "../Properties/Resources.Designer.h"

namespace MapWindow
{
	namespace Controls
	{
		namespace Tiles
		{
			using namespace MapWinGIS;
#if defined(OCX_VERSION49)
int TileSettings::errorCount = 0;
#endif

#if defined(OCX_VERSION49)
			void TileSettings::Read(Tiles *tiles)
			{
				if (tiles == nullptr)
				{
					throw std::invalid_argument("Reference to the tiles wasn't passed");
				}

				XElement *root = XElement::Load(GetFilename());
				std::wstring ns = root->GetDefaultNamespace().NamespaceName;

				auto list = from p in root->Descendants(XName::Get(L"DefaultProvider", ns)) where p::Attribute(L"Selected")->Value != L"0" select p;

				// setting versions
				for (auto item : list)
				{
					tkTileProvider *p = static_cast<tkTileProvider*>(static_cast<int>(item->Attribute(L"Id")->Value));
					int index = tiles->Providers->get_IndexByProvider(p);
					tiles->Providers->set_Version(index, item->Attribute(L"Version")->Value);
				}

				// updating custom providers
				tiles->Providers->Clear(false);
				auto list2 = from p in root->Descendants(XName::Get(L"CustomProvider", ns)) where p::Attribute(L"Selected")->Value != L"0" select new {Id = static_cast<int>(p::Attribute(L"Id")->Value), Name = p::Attribute(L"Name")->Value, Url = p::Attribute(L"UrlPattern")->Value, Projection = static_cast<int>(p::Attribute(L"Projection")->Value)};

				for (auto item : list2)
				{
					tiles->Providers->Add(item->Id, item->Name, item->Url, static_cast<tkTileProjection*>(item->Projection), 0, 17);
				}
			}
#endif

#if defined(OCX_VERSION49)
			void TileSettings::SaveTreeState(TreeView *tree)
			{
				if (tree->Nodes->Count == 0)
				{
					return;
				}

				try
				{
					std::unordered_map<std::wstring, bool> state;

					TreeNode *node = tree->Nodes[0];
					for (auto g : node->Nodes)
					{
						state.emplace(g->Text, g->IsExpanded);
					}

					XElement *el = XElement::Load(GetFilename());
					std::wstring ns = el->GetDefaultNamespace().NamespaceName;

					auto list = from g in el->Descendants(XName::Get(L"TileGroup", ns)) select g;

					for (auto item : list)
					{
						std::wstring name = item->Attribute(L"Name")->Value;
						if (state.find(name) != state.end())
						{
							item->Attribute(L"Expanded")->Value = state[name] ? L"1" : L"0";
						}
					}
					el->Save(GetFilename());
				}
				catch (const std::runtime_error &ex)
				{
					Debug::WriteLine(ex.what());
				}
			}
#endif

#if defined(OCX_VERSION49)
			void TileSettings::FillProviderTree(TreeView *tree, int selectedProvider)
			{
				tree->Nodes->Clear();
				TreeNode *node = tree->Nodes->Add(L"Providers");
				node->Expand();

				XElement *root = XElement::Load(GetFilename());
				std::wstring ns = root->GetDefaultNamespace().NamespaceName;

				auto list = from p in root->Descendants(XName::Get(L"TileGroup", ns)) select p;
				for (auto g : list)
				{
					std::wstring id = g->Attribute(L"Id")->Value;
					auto providers = from p in root->Descendants(XName::Get(L"DefaultProvider", ns)) where p::Attribute(L"GroupId")->Value == id && p::Attribute(L"Selected")->Value != L"0" select p;

					auto custom = from p in root->Descendants(XName::Get(L"CustomProvider", ns)) where p::Attribute(L"GroupId")->Value == id && p::Attribute(L"Selected")->Value != L"0" select p;

					if (providers->Count() > 0 || custom->Count() > 0)
					{
						TreeNode *group = node->Nodes->Add(g->Attribute(L"Name")->Value);

						for (auto item : providers)
						{
							TreeNode *n = new TreeNode(item->Attribute(L"Name")->Value);
							n->Tag = static_cast<int>(item->Attribute(L"Id")->Value);
							group->Nodes->Add(n);

							if (static_cast<int>(n->Tag) == selectedProvider)
							{
								tree->SelectedNode = n;
							}
						}

						for (auto item : custom)
						{
							TreeNode *n = new TreeNode(item->Attribute(L"Name")->Value);
							n->Tag = static_cast<int>(item->Attribute(L"Id")->Value);
							group->Nodes->Add(n);

							if (static_cast<int>(n->Tag) == selectedProvider)
							{
								tree->SelectedNode = n;
							}
						}

						if (g->Attribute(L"Expanded")->Value != L"0")
						{
							group->Expand();
						}
					}
				}
			}
#endif

#if defined(OCX_VERSION49)
			void TileSettings::CreateImageList(TreeView *tree)
			{
				if (tree->ImageList == nullptr)
				{
					ImageList *list = new ImageList();
					list->ColorDepth = ColorDepth::Depth24Bit;
					Bitmap tempVar(MapWindow::Controls::Properties::Resources::getmap(), new Size(16, 16));
					list->Images->Add(&tempVar);
					Bitmap tempVar2(MapWindow::Controls::Properties::Resources::getfolder(), new Size(16, 16));
					list->Images->Add(&tempVar2);
					Bitmap tempVar3(MapWindow::Controls::Properties::Resources::getfolder_open(), new Size(16, 16));
					list->Images->Add(&tempVar3);
					tree->ImageList = list;
				}
			}
#endif

#if defined(OCX_VERSION49)
			bool TileSettings::Validate()
			{
				XDocument *doc = XDocument::Load(GetFilename());
				XmlSchemaSet *set = new XmlSchemaSet();
				set->Add(L"", GetSchemaName());

				ValidationEventHandler del = [&] (std::any sender, System::Xml::Schema::ValidationEventArgs e) {ValidationHandler(sender, e);};
				errorCount = 0;
				doc->Validate(set, del);
				return errorCount == 0;
			}
#endif

#if defined(OCX_VERSION49)
			void TileSettings::ValidationHandler(std::any o, ValidationEventArgs *e)
			{
				Debug::WriteLine(e->Message);
				errorCount++;
			}
#endif

#if defined(OCX_VERSION49)
			bool TileSettings::ValidateByDom()
			{
				std::wstring path = GetSchemaName();
				XmlReaderSettings *settings = nullptr;
				if (FileSystem::fileExists(path))
				{
					settings = new XmlReaderSettings();
					settings->ValidationType = ValidationType::Schema;
					settings->Schemas->Add(L"", path);
					settings->ValidationEventHandler += new System::Xml::Schema::ValidationEventHandler(settings_ValidationEventHandler);
				}

				errorCount = 0;
				XmlReader *reader = XmlReader::Create(GetFilename(), settings);
				while (reader->Read())
				{
				}; // first run the validation;
				// it protects from situation when the process is broken half way through

				return errorCount == 0;
			}
#endif

#if defined(OCX_VERSION49)
			void TileSettings::settings_ValidationEventHandler(std::any sender, System::Xml::Schema::ValidationEventArgs *e)
			{
				Debug::WriteLine(e->Message);
				errorCount++;
			}
#endif

#if defined(OCX_VERSION49)
			std::wstring TileSettings::GetFilename()
			{
				std::wstring filename = Application::StartupPath + LR"(\tileproviders.xml)";
				if (!FileSystem::fileExists(filename))
				{
					throw FileNotFoundException("Tile settings were not found: " + filename);
				}
				return filename;
			}
#endif

#if defined(OCX_VERSION49)
			std::wstring TileSettings::GetSchemaName()
			{
				std::wstring filename = Application::StartupPath + LR"(\tileproviders.xsd)";
				if (!FileSystem::fileExists(filename))
				{
					throw FileNotFoundException("Validation schema wasn't found: " + filename);
				}
				return filename;
			}
#endif
		}
	}
}
