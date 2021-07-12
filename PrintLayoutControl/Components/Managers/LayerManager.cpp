#include "LayerManager.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Diagnostics;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::PluginInterfaces;
using namespace System::Windows::Forms;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		IList<ILayer^> ^LayerManager::ActiveProjectLayers::get()
		{
			return _activeProjectLayers;
		}

		void LayerManager::ActiveProjectLayers::set(IList<ILayer^> ^value)
		{
			_activeProjectLayers = value;
		}

		ILayerManager ^LayerManager::DefaultLayerManager::get()
		{
			if (LayerManager::_defaultLayerManager == nullptr)
			{
				_defaultLayerManager = gcnew LayerManager();
			}
			return LayerManager::_defaultLayerManager;

		}

		void LayerManager::DefaultLayerManager::set(ILayerManager ^value)
		{
			LayerManager::_defaultLayerManager = value;
		}

		LayerManager::LayerManager()
		{
		   // InitializeComponent();

			_defaultLayerManager = this;
			_layerProviders = gcnew List<ILayerProvider^>();
			_layerProviders->Add(gcnew ShapefileLayerProvider()); // .shp files
			_layerProviders->Add(gcnew BinaryLayerProvider()); // .bgd files


			String ^path = System::Windows::Forms::Application::ExecutablePath;
			_layerProviderDirectories = gcnew List<String^>();
			_layerProviderDirectories->Add(System::IO::Path::GetDirectoryName(path) + "\\Plugins");
			_preferredProviders = gcnew Dictionary<String^, ILayerProvider^>();

		}

		List<String^> ^LayerManager::GetSupportedExtensions(String ^DialogFilter)
		{
			List<String^> ^extensions = gcnew List<String^>();
			array<String^> ^formats = DialogFilter->Split('|');
			array<Char> ^wild = {'*'};
			// We don't care about the description strings, just the extensions.
			for (int i = 1; i < formats->Length; i += 2)
			{
				// Multiple extension types are separated by semicolons
				array<String^> ^potentialExtensions = formats[i]->Split(';');
				for each (String ^potentialExtension in potentialExtensions)
				{
					String ^ext = potentialExtension->TrimStart(wild);
					if (extensions->Contains(ext) == false)
					{
						extensions->Add(ext);
					}
				}


			}
			return extensions;

		}

		IRasterLayer ^LayerManager::OpenRasterLayer()
		{
			OpenFileDialog ^ofd = gcnew OpenFileDialog();
			ofd->Filter = RasterReadFilter;
			if (ofd->ShowDialog() != DialogResult::OK)
			{
				return nullptr;
			}
			return dynamic_cast<IRasterLayer^>(OpenLayer(ofd->FileName, this->LoadInRam, nullptr, this->ProgressHandler));

		}

		IFeatureLayer ^LayerManager::OpenVectorLayer()
		{
			OpenFileDialog ^ofd = gcnew OpenFileDialog();
			ofd->Filter = VectorReadFilter;
			if (ofd->ShowDialog() != DialogResult::OK)
			{
				return nullptr;
			}
			return dynamic_cast<IFeatureLayer^>(OpenLayer(ofd->FileName, this->LoadInRam, nullptr, this->ProgressHandler));

		}

		IRasterLayer ^LayerManager::OpenRasterLayer(String ^filename)
		{
			return dynamic_cast<IRasterLayer^>(OpenLayer(filename, this->LoadInRam, nullptr, this->ProgressHandler));

		}

		IFeatureLayer ^LayerManager::OpenVectorLayer(String ^filename)
		{
			return dynamic_cast<IFeatureLayer^>(OpenLayer(filename, this->LoadInRam, nullptr, this->ProgressHandler));
		}

		ILayer ^LayerManager::OpenImageLayer()
		{
			OpenFileDialog ^ofd = gcnew OpenFileDialog();
			ofd->Filter = ImageReadFilter;
			if (ofd->ShowDialog() != DialogResult::OK)
			{
				return nullptr;
			}
			return OpenLayer(ofd->FileName, this->LoadInRam, nullptr, this->ProgressHandler);

		}

		ILayer ^LayerManager::OpenLayer(ICollection<ILayer^> ^container)
		{
			OpenFileDialog ^ofd = gcnew OpenFileDialog();
			ofd->Filter = DialogReadFilter;
			if (ofd->ShowDialog() != DialogResult::OK)
			{
				return nullptr;
			}
			return OpenLayer(ofd->FileName, this->LoadInRam, container, this->ProgressHandler);
		}

		ILayer ^LayerManager::OpenLayer(IProgressHandler ^progressHandler)
		{
			OpenFileDialog ^ofd = gcnew OpenFileDialog();
			ofd->Filter = DialogReadFilter;
			if (ofd->ShowDialog() != DialogResult::OK)
			{
				return nullptr;
			}
			return OpenLayer(ofd->FileName, this->LoadInRam, nullptr, progressHandler);
		}

		ILayer ^LayerManager::OpenLayer()
		{
			OpenFileDialog ^ofd = gcnew OpenFileDialog();
			ofd->Filter = DialogReadFilter;
			if (ofd->ShowDialog() != DialogResult::OK)
			{
				return nullptr;
			}
			return OpenLayer(ofd->FileName, this->LoadInRam, nullptr, this->ProgressHandler);
		}

		ILayer ^LayerManager::OpenLayer(String ^filename)
		{
			return OpenLayer(filename, this->LoadInRam, nullptr, this->ProgressHandler);

		}

		ILayer ^LayerManager::OpenLayer(String ^filename, ICollection<ILayer^> ^container)
		{
			return OpenLayer(filename, this->LoadInRam, container, this->ProgressHandler);
		}

		ILayer ^LayerManager::OpenLayer(String ^filename, IProgressHandler ^progressHandler)
		{
			return OpenLayer(filename, this->LoadInRam, nullptr, progressHandler);
		}

		ILayer ^LayerManager::OpenLayer(String ^filename, bool inRam, ICollection<ILayer^> ^container, IProgressHandler ^progressHandler)
		{
			// To Do: Add Customization that allows users to specify which plugins to use in priority order.
			ILayer ^result;

			// First check for the extension in the preferred plugins list

			String ^ext = System::IO::Path::GetExtension(filename);
			if (_preferredProviders->ContainsKey(ext))
			{
				result = _preferredProviders[ext]->OpenLayer(filename, inRam, container, progressHandler);
				if (result != nullptr)
				{
					return result;
				}
				// if we get here, we found the provider, but it did not succeed in opening the file.
			}

			// Then check the general list of developer specified providers... but not the directory providers

			for each (ILayerProvider ^dp in _layerProviders)
			{
				if (GetSupportedExtensions(dp->DialogReadFilter)->Contains(ext))
				{
					// attempt to open with the filename.
					result = dp->OpenLayer(filename, inRam, container, progressHandler);
					if (result != nullptr)
					{
						return result;

					}
				}
			}

			throw gcnew ApplicationException(MessageStrings::FileTypeNotSupported);

		}

		IRasterLayer ^LayerManager::CreateRasterLayer(String ^name, String ^driverCode, int xSize, int ySize, int numBands, Type ^dataType, array<String^> ^options)
		{
			IRasterLayer ^result;

			// First check for the extension in the preferred plugins list

			String ^ext = System::IO::Path::GetExtension(name);
			if (_preferredProviders->ContainsKey(ext))
			{
				IRasterLayerProvider ^rp = dynamic_cast<IRasterLayerProvider^>(_preferredProviders[ext]);
				if (rp != nullptr)
				{
					result = rp->Create(name, driverCode, xSize, ySize, numBands, dataType, options);
					if (result != nullptr)
					{
						return result;
					}
				}

				// if we get here, we found the provider, but it did not succeed in opening the file.
			}

			// Then check the general list of developer specified providers... but not the directory providers

			for each (ILayerProvider ^dp in _layerProviders)
			{
				if (GetSupportedExtensions(dp->DialogReadFilter)->Contains(ext))
				{
					IRasterLayerProvider ^rp = dynamic_cast<IRasterLayerProvider^>(dp);
					if (rp != nullptr)
					{
						// attempt to open with the filename.
						result = rp->Create(name, driverCode, xSize, ySize, numBands, dataType, options);
						if (result != nullptr)
						{
							return result;

						}

					}

				}
			}

			throw gcnew ApplicationException(MessageStrings::FileTypeNotSupported);

		}

		List<ILayerProvider^> ^LayerManager::LayerProviders::get()
		{
			return _layerProviders;
		}

		void LayerManager::LayerProviders::set(List<ILayerProvider^> ^value)
		{
			_layerProviders = value;
		}

		List<String^> ^LayerManager::LayerProviderDirectories::get()
		{
			return _layerProviderDirectories;
		}

		void LayerManager::LayerProviderDirectories::set(List<String^> ^value)
		{
			_layerProviderDirectories = value;
		}

		String ^LayerManager::DialogReadFilter::get()
		{
			// The developer can bypass the default behavior simply by caching something here.
			if (_dialogReadFilter != nullptr)
			{
				return _dialogReadFilter;
			}

			String ^result;
			List<String^> ^extensions = gcnew List<String^>();
			List<String^> ^rasterExtensions = gcnew List<String^>();
			List<String^> ^vectorExtensions = gcnew List<String^>();
			List<String^> ^imageExtensions = gcnew List<String^>();

			for each (KeyValuePair<String^, ILayerProvider^> ^item in _preferredProviders)
			{
				// we don't have to check for uniqueness here because it is enforced by the HashTable
				extensions->Add(item.Key);
			}

			for each (ILayerProvider ^dp in _layerProviders)
			{
				array<String^> ^formats = dp->DialogReadFilter->Split('|');
				// We don't care about the description strings, just the extensions.
				for (int i = 1; i < formats->Length; i += 2)
				{
					// Multiple extension types are separated by semicolons
					array<String^> ^potentialExtensions = formats[i]->Split(';');
					for each (String ^potentialExtension in potentialExtensions)
					{
						if (extensions->Contains(potentialExtension) == false)
						{
							extensions->Add(potentialExtension);
							if (dynamic_cast<IRasterProvider^>(dp) != nullptr)
							{
								rasterExtensions->Add(potentialExtension);
							}
							if (dynamic_cast<VectorProvider^>(dp) != nullptr)
							{
								vectorExtensions->Add(potentialExtension);
							}
							if (dynamic_cast<IImageDataProvider^>(dp) != nullptr)
							{
								imageExtensions->Add(potentialExtension);
							}
						}
					}
				}
			}

			// We now have a list of all the file extensions supported
			result = "All Supported Formats|" + String::Join(";", extensions->ToArray());
			if (vectorExtensions->Count > 0)
			{
				result += "|Vectors|" + String::Join(";", vectorExtensions->ToArray());
			}
			if (rasterExtensions->Count > 0)
			{
				result += "|Rasters|" + String::Join(";", rasterExtensions->ToArray());
			}
			if (imageExtensions->Count > 0)
			{
				result += "|Images|" + String::Join(";", imageExtensions->ToArray());
			}

			for each (KeyValuePair<String^, ILayerProvider^> ^item in _preferredProviders)
			{
				// we don't have to check for uniqueness here because it is enforced by the HashTable
				result += "| [" + item.Key + "] - " + item.Value->Name + "| " + item.Key;
			}
			// Now add each of the individual lines, prepended with the provider name
			for each (ILayerProvider ^dp in _layerProviders)
			{
				array<String^> ^formats = dp->DialogReadFilter->Split('|');
				String ^potentialFormat = nullptr;
				for (int i = 0; i < formats->Length; i++)
				{

					if (i % 2 == 0)
					{
						// For descriptions, prepend the name:
						potentialFormat = "|" + dp->Name + " - " + formats[i];
					}
					else
					{
						// don't add this format if it was already added by a "preferred data provider"
						if (_preferredProviders->ContainsKey(formats[i]) == false)
						{
							result += potentialFormat;
							result += "|" + formats[i];
						}
					}

				}
			}
			result += "|All Files (*.*) |*.*";
			return result;
		}

		void LayerManager::DialogReadFilter::set(String ^value)
		{
			_dialogReadFilter = value;
		}

		String ^LayerManager::DialogWriteFilter::get()
		{
			// Setting this to something overrides the default 
			if (_dialogWriteFilter != nullptr)
			{
				return _dialogWriteFilter;
			}

			String ^result = nullptr;
			List<String^> ^extensions = gcnew List<String^>();
			List<String^> ^rasterExtensions = gcnew List<String^>();
			List<String^> ^vectorExtensions = gcnew List<String^>();
			List<String^> ^imageExtensions = gcnew List<String^>();

			for each (KeyValuePair<String^, ILayerProvider^> ^item in _preferredProviders)
			{
				extensions->Add(item.Key);
			}

			for each (ILayerProvider ^dp in _layerProviders)
			{
				array<String^> ^formats = dp->DialogWriteFilter->Split('|');

				// We don't care about the description strings, just the extensions.
				for (int i = 1; i < formats->Length; i += 2)
				{
					// Multiple extension types are separated by semicolons
					array<String^> ^potentialExtensions = formats[i]->Split(';');
					for each (String ^potentialExtension in potentialExtensions)
					{
						if (extensions->Contains(potentialExtension) == false)
						{
							extensions->Add(potentialExtension);
							if (dynamic_cast<IRasterProvider^>(dp) != nullptr)
							{
								rasterExtensions->Add(potentialExtension);
							}
							if (dynamic_cast<VectorProvider^>(dp) != nullptr)
							{
								vectorExtensions->Add(potentialExtension);
							}
							if (dynamic_cast<IImageDataProvider^>(dp) != nullptr)
							{
								imageExtensions->Add(potentialExtension);
							}
						}
					}


				}
			}


			// We now have a list of all the file extensions supported
			result = "All Supported Formats|" + String::Join(";", extensions->ToArray());

			if (vectorExtensions->Count > 0)
			{
				result += "|Vectors|" + String::Join(";", vectorExtensions->ToArray());
			}
			if (rasterExtensions->Count > 0)
			{
				result += "|Rasters|" + String::Join(";", rasterExtensions->ToArray());
			}
			if (imageExtensions->Count > 0)
			{
				result += "|Images|" + String::Join(";", imageExtensions->ToArray());
			}


			for each (KeyValuePair<String^, ILayerProvider^> ^item in _preferredProviders)
			{
				// we don't have to check for uniqueness here because it is enforced by the HashTable
				result += "| [" + item.Key + "] - " + item.Value->Name + "| " + item.Key;
			}

			// Now add each of the individual lines, prepended with the provider name
			for each (ILayerProvider ^dp in _layerProviders)
			{
				array<String^> ^formats = dp->DialogWriteFilter->Split('|');
				String ^potentialFormat = nullptr;
				for (int i = 0; i < formats->Length; i++)
				{
					if (i % 2 == 0)
					{
						// For descriptions, prepend the name:
						potentialFormat += "|" + dp->Name + " - " + formats[i];
					}
					else
					{
						if (_preferredProviders->ContainsKey(formats[i]) == false)
						{
							result += potentialFormat;
							result += "|" + formats[i];
						}
					}

				}
			}

			result += "|All Files (*.*) |*.*";
			return result;
		}

		void LayerManager::DialogWriteFilter::set(String ^value)
		{
			_dialogWriteFilter = value;
		}

		String ^LayerManager::RasterReadFilter::get()
		{
			// The developer can bypass the default behavior simply by caching something here.
			if (_rasterReadFilter != nullptr)
			{
				return _rasterReadFilter;
			}

			String ^result;
			List<String^> ^extensions = gcnew List<String^>();


			for each (KeyValuePair<String^, ILayerProvider^> ^item in _preferredProviders)
			{
				if (dynamic_cast<IRasterProvider^>(item.Value) != nullptr)
				{
					// we don't have to check for uniqueness here because it is enforced by the HashTable
					extensions->Add(item.Key);
				}
			}

			for each (ILayerProvider ^dp in _layerProviders)
			{
				array<String^> ^formats = dp->DialogReadFilter->Split('|');
				// We don't care about the description strings, just the extensions.
				for (int i = 1; i < formats->Length; i += 2)
				{
					// Multiple extension types are separated by semicolons
					array<String^> ^potentialExtensions = formats[i]->Split(';');
					for each (String ^potentialExtension in potentialExtensions)
					{
						if (extensions->Contains(potentialExtension) == false)
						{

							if (dynamic_cast<IRasterProvider^>(dp) != nullptr)
							{
								extensions->Add(potentialExtension);
							}

						}
					}
				}
			}

			// We now have a list of all the file extensions supported
			result = "Rasters|" + String::Join(";", extensions->ToArray());

			for each (KeyValuePair<String^, ILayerProvider^> ^item in _preferredProviders)
			{
				if (dynamic_cast<IRasterProvider^>(item.Value) != nullptr)
				{
					// we don't have to check for uniqueness here because it is enforced by the HashTable
					result += "| [" + item.Key + "] - " + item.Value->Name + "| " + item.Key;
				}
			}
			// Now add each of the individual lines, prepended with the provider name
			for each (ILayerProvider ^dp in _layerProviders)
			{
				array<String^> ^formats = dp->DialogReadFilter->Split('|');
				String ^potentialFormat = nullptr;
				for (int i = 0; i < formats->Length; i++)
				{

					if (i % 2 == 0)
					{
						// For descriptions, prepend the name:
						potentialFormat = "|" + dp->Name + " - " + formats[i];
					}
					else
					{
						// don't add this format if it was already added by a "preferred data provider"
						if (_preferredProviders->ContainsKey(formats[i]) == false)
						{
							if (dynamic_cast<IRasterProvider^>(dp) != nullptr)
							{
								result += potentialFormat;
								result += "|" + formats[i];
							}
						}
					}

				}
			}
			result += "|All Files (*.*) |*.*";
			return result;
		}

		void LayerManager::RasterReadFilter::set(String ^value)
		{
			_rasterReadFilter = value;
		}

		String ^LayerManager::RasterWriteFilter::get()
		{
			// Setting this to something overrides the default 
			if (_rasterWriteFilter != nullptr)
			{
				return _rasterWriteFilter;
			}

			String ^result = nullptr;
			List<String^> ^extensions = gcnew List<String^>();


			for each (KeyValuePair<String^, ILayerProvider^> ^item in _preferredProviders)
			{
				if (dynamic_cast<IRasterProvider^>(item.Value) != nullptr)
				{
					extensions->Add(item.Key);
				}
			}

			for each (ILayerProvider ^dp in _layerProviders)
			{
				array<String^> ^formats = dp->DialogWriteFilter->Split('|');

				// We don't care about the description strings, just the extensions.
				for (int i = 1; i < formats->Length; i += 2)
				{
					// Multiple extension types are separated by semicolons
					array<String^> ^potentialExtensions = formats[i]->Split(';');
					for each (String ^potentialExtension in potentialExtensions)
					{
						if (extensions->Contains(potentialExtension) == false)
						{

							if (dynamic_cast<IRasterProvider^>(dp) != nullptr)
							{
								extensions->Add(potentialExtension);
							}

						}
					}


				}
			}


			// We now have a list of all the file extensions supported

			if (extensions->Count > 0)
			{
				result += "Rasters|" + String::Join(";", extensions->ToArray());
			}


			for each (KeyValuePair<String^, ILayerProvider^> ^item in _preferredProviders)
			{
				if (dynamic_cast<IRasterProvider^>(item.Value) != nullptr)
				{
					// we don't have to check for uniqueness here because it is enforced by the HashTable
					result += "| [" + item.Key + "] - " + item.Value->Name + "| " + item.Key;
				}
			}


			// Now add each of the individual lines, prepended with the provider name
			for each (ILayerProvider ^dp in _layerProviders)
			{
				array<String^> ^formats = dp->DialogWriteFilter->Split('|');
				String ^potentialFormat = nullptr;
				for (int i = 0; i < formats->Length; i++)
				{
					if (i % 2 == 0)
					{
						// For descriptions, prepend the name:
						potentialFormat += "|" + dp->Name + " - " + formats[i];
					}
					else
					{
						if (_preferredProviders->ContainsKey(formats[i]) == false)
						{
							if (dynamic_cast<IRasterProvider^>(dp) != nullptr)
							{
								result += potentialFormat;
								result += "|" + formats[i];
							}
						}
					}

				}
			}

			result += "|All Files (*.*) |*.*";
			return result;
		}

		void LayerManager::RasterWriteFilter::set(String ^value)
		{
			_rasterWriteFilter = value;
		}

		String ^LayerManager::VectorReadFilter::get()
		{
			// The developer can bypass the default behavior simply by caching something here.
			if (_vectorReadFilter != nullptr)
			{
				return _vectorReadFilter;
			}

			String ^result = nullptr;
			List<String^> ^extensions = gcnew List<String^>();


			for each (KeyValuePair<String^, ILayerProvider^> ^item in _preferredProviders)
			{
				if (dynamic_cast<VectorProvider^>(item.Value) != nullptr)
				{
					// we don't have to check for uniqueness here because it is enforced by the HashTable
					extensions->Add(item.Key);
				}
			}

			for each (ILayerProvider ^dp in _layerProviders)
			{
				array<String^> ^formats = dp->DialogReadFilter->Split('|');
				// We don't care about the description strings, just the extensions.
				for (int i = 1; i < formats->Length; i += 2)
				{
					// Multiple extension types are separated by semicolons
					array<String^> ^potentialExtensions = formats[i]->Split(';');
					for each (String ^potentialExtension in potentialExtensions)
					{
						if (extensions->Contains(potentialExtension) == false)
						{


							if (dynamic_cast<VectorProvider^>(dp) != nullptr)
							{
								extensions->Add(potentialExtension);
							}

						}
					}
				}
			}

			// We now have a list of all the file extensions supported

			if (extensions->Count > 0)
			{
				result += "Vectors|" + String::Join(";", extensions->ToArray());
			}


			for each (KeyValuePair<String^, ILayerProvider^> ^item in _preferredProviders)
			{
				if (dynamic_cast<VectorProvider^>(item.Value) != nullptr)
				{
					// we don't have to check for uniqueness here because it is enforced by the HashTable
					result += "| [" + item.Key + "] - " + item.Value->Name + "| " + item.Key;
				}
			}
			// Now add each of the individual lines, prepended with the provider name
			for each (ILayerProvider ^dp in _layerProviders)
			{
				array<String^> ^formats = dp->DialogReadFilter->Split('|');
				String ^potentialFormat = nullptr;
				for (int i = 0; i < formats->Length; i++)
				{

					if (i % 2 == 0)
					{
						// For descriptions, prepend the name:
						potentialFormat = "|" + dp->Name + " - " + formats[i];
					}
					else
					{
						// don't add this format if it was already added by a "preferred data provider"
						if (_preferredProviders->ContainsKey(formats[i]) == false)
						{
							if (dynamic_cast<VectorProvider^>(dp) != nullptr)
							{
								result += potentialFormat;
								result += "|" + formats[i];
							}
						}
					}

				}
			}
			result += "|All Files (*.*) |*.*";
			return result;
		}

		void LayerManager::VectorReadFilter::set(String ^value)
		{
			_vectorReadFilter = value;
		}

		String ^LayerManager::VectorWriteFilter::get()
		{
			// Setting this to something overrides the default 
			if (_vectorWriteFilter != nullptr)
			{
				return _vectorWriteFilter;
			}

			String ^result = nullptr;
			List<String^> ^extensions = gcnew List<String^>();
			List<String^> ^rasterExtensions = gcnew List<String^>();
			List<String^> ^vectorExtensions = gcnew List<String^>();
			List<String^> ^imageExtensions = gcnew List<String^>();

			for each (KeyValuePair<String^, ILayerProvider^> ^item in _preferredProviders)
			{
				extensions->Add(item.Key);
			}

			for each (ILayerProvider ^dp in _layerProviders)
			{
				array<String^> ^formats = dp->DialogWriteFilter->Split('|');

				// We don't care about the description strings, just the extensions.
				for (int i = 1; i < formats->Length; i += 2)
				{
					// Multiple extension types are separated by semicolons
					array<String^> ^potentialExtensions = formats[i]->Split(';');
					for each (String ^potentialExtension in potentialExtensions)
					{
						if (extensions->Contains(potentialExtension) == false)
						{


							if (dynamic_cast<VectorProvider^>(dp) != nullptr)
							{
								extensions->Add(potentialExtension);
							}

						}
					}


				}
			}


			// We now have a list of all the file extensions supported
			result = "All Supported Formats|" + String::Join(";", extensions->ToArray());

			if (extensions->Count > 0)
			{
				result += "|Vectors|" + String::Join(";", extensions->ToArray());
			}

			for each (KeyValuePair<String^, ILayerProvider^> ^item in _preferredProviders)
			{
				if (dynamic_cast<VectorProvider^>(item.Value) != nullptr)
				{
					// we don't have to check for uniqueness here because it is enforced by the HashTable
					result += "| [" + item.Key + "] - " + item.Value->Name + "| " + item.Key;
				}
			}


			// Now add each of the individual lines, prepended with the provider name
			for each (ILayerProvider ^dp in _layerProviders)
			{
				array<String^> ^formats = dp->DialogWriteFilter->Split('|');
				String ^potentialFormat = nullptr;
				for (int i = 0; i < formats->Length; i++)
				{
					if (i % 2 == 0)
					{
						// For descriptions, prepend the name:
						potentialFormat += "|" + dp->Name + " - " + formats[i];
					}
					else
					{
						if (_preferredProviders->ContainsKey(formats[i]) == false)
						{
							if (dynamic_cast<VectorProvider^>(dp) != nullptr)
							{
								result += potentialFormat;
								result += "|" + formats[i];
							}
						}
					}

				}
			}

			result += "|All Files (*.*) |*.*";
			return result;
		}

		void LayerManager::VectorWriteFilter::set(String ^value)
		{
			_vectorWriteFilter = value;
		}

		String ^LayerManager::ImageReadFilter::get()
		{
			// The developer can bypass the default behavior simply by caching something here.
			if (_imageReadFilter != nullptr)
			{
				return _imageReadFilter;
			}

			String ^result = nullptr;
			List<String^> ^extensions = gcnew List<String^>();


			for each (KeyValuePair<String^, ILayerProvider^> ^item in _preferredProviders)
			{
				if (dynamic_cast<IImageDataProvider^>(item.Value) != nullptr)
				{
					// we don't have to check for uniqueness here because it is enforced by the HashTable
					extensions->Add(item.Key);
				}
			}

			for each (ILayerProvider ^dp in _layerProviders)
			{
				array<String^> ^formats = dp->DialogReadFilter->Split('|');
				// We don't care about the description strings, just the extensions.
				for (int i = 1; i < formats->Length; i += 2)
				{
					// Multiple extension types are separated by semicolons
					array<String^> ^potentialExtensions = formats[i]->Split(';');
					for each (String ^potentialExtension in potentialExtensions)
					{
						if (extensions->Contains(potentialExtension) == false)
						{


							if (dynamic_cast<IImageDataProvider^>(dp) != nullptr)
							{
								extensions->Add(potentialExtension);
							}
						}
					}
				}
			}

			// We now have a list of all the file extensions supported

			if (extensions->Count > 0)
			{
				result += "Images|" + String::Join(";", extensions->ToArray());
			}

			for each (KeyValuePair<String^, ILayerProvider^> ^item in _preferredProviders)
			{
				if (dynamic_cast<IImageDataProvider^>(item.Value) != nullptr)
				{
					// we don't have to check for uniqueness here because it is enforced by the HashTable
					result += "| [" + item.Key + "] - " + item.Value->Name + "| " + item.Key;
				}
			}
			// Now add each of the individual lines, prepended with the provider name
			for each (ILayerProvider ^dp in _layerProviders)
			{
				array<String^> ^formats = dp->DialogReadFilter->Split('|');
				String ^potentialFormat = nullptr;
				for (int i = 0; i < formats->Length; i++)
				{

					if (i % 2 == 0)
					{
						// For descriptions, prepend the name:
						potentialFormat = "|" + dp->Name + " - " + formats[i];
					}
					else
					{
						// don't add this format if it was already added by a "preferred data provider"
						if (_preferredProviders->ContainsKey(formats[i]) == false)
						{
							if (dynamic_cast<IImageDataProvider^>(dp) != nullptr)
							{
								result += potentialFormat;
								result += "|" + formats[i];
							}
						}
					}

				}
			}
			result += "|All Files (*.*) |*.*";
			return result;
		}

		void LayerManager::ImageReadFilter::set(String ^value)
		{
			_imageReadFilter = value;
		}

		String ^LayerManager::ImageWriteFilter::get()
		{
			// Setting this to something overrides the default 
			if (_imageWriteFilter != nullptr)
			{
				return _imageWriteFilter;
			}

			String ^result = nullptr;
			List<String^> ^extensions = gcnew List<String^>();


			for each (KeyValuePair<String^, ILayerProvider^> ^item in _preferredProviders)
			{
				extensions->Add(item.Key);
			}

			for each (ILayerProvider ^dp in _layerProviders)
			{
				array<String^> ^formats = dp->DialogWriteFilter->Split('|');

				// We don't care about the description strings, just the extensions.
				for (int i = 1; i < formats->Length; i += 2)
				{
					// Multiple extension types are separated by semicolons
					array<String^> ^potentialExtensions = formats[i]->Split(';');
					for each (String ^potentialExtension in potentialExtensions)
					{
						if (extensions->Contains(potentialExtension) == false)
						{


							if (dynamic_cast<IImageDataProvider^>(dp) != nullptr)
							{
								extensions->Add(potentialExtension);
							}
						}
					}


				}
			}


			// We now have a list of all the file extensions supported

			if (extensions->Count > 0)
			{
				result += "Images|" + String::Join(";", extensions->ToArray());
			}


			for each (KeyValuePair<String^, ILayerProvider^> ^item in _preferredProviders)
			{
				if (dynamic_cast<IImageDataProvider^>(item.Value) != nullptr)
				{
					// we don't have to check for uniqueness here because it is enforced by the HashTable
					result += "| [" + item.Key + "] - " + item.Value->Name + "| " + item.Key;
				}
			}

			// Now add each of the individual lines, prepended with the provider name
			for each (ILayerProvider ^dp in _layerProviders)
			{
				array<String^> ^formats = dp->DialogWriteFilter->Split('|');
				String ^potentialFormat = nullptr;
				for (int i = 0; i < formats->Length; i++)
				{
					if (i % 2 == 0)
					{
						// For descriptions, prepend the name:
						potentialFormat += "|" + dp->Name + " - " + formats[i];
					}
					else
					{
						if (_preferredProviders->ContainsKey(formats[i]) == false)
						{
							if (dynamic_cast<IImageDataProvider^>(dp) != nullptr)
							{
								result += potentialFormat;
								result += "|" + formats[i];
							}
						}
					}

				}
			}

			result += "|All Files (*.*) |*.*";
			return result;
		}

		void LayerManager::ImageWriteFilter::set(String ^value)
		{
			_imageWriteFilter = value;
		}

		bool LayerManager::LoadInRam::get()
		{
			return _loadInRam;
		}

		void LayerManager::LoadInRam::set(bool value)
		{
			_loadInRam = value;
		}

		System::Collections::Generic::Dictionary<String^, ILayerProvider^> ^LayerManager::PreferredProviders::get()
		{
			return _preferredProviders;
		}

		void LayerManager::PreferredProviders::set(System::Collections::Generic::Dictionary<String^, ILayerProvider^> ^value)
		{
			_preferredProviders = value;
		}

		IProgressHandler ^LayerManager::ProgressHandler::get()
		{
			return _progressHandler;
		}

		void LayerManager::ProgressHandler::set(IProgressHandler ^value)
		{
			_progressHandler = value;
		}

		void LayerManager::OnProvidersLoaded(List<ILayerProvider^> ^list)
		{
			DirectoryProvidersLoaded(this, gcnew TopoGraphicxGIS::Main::LayerProviders(list));
		}

		void LayerManager::InitializeComponent()
		{
			components = gcnew System::ComponentModel::Container();
		}

		List<ILayerProvider^> ^LayerManager::LoadProvidersFromDirectories()
		{

			array<Type^> ^CoClassList;
			array<Type^> ^InfcList;
			System::Reflection::Assembly ^asm_Renamed;
			List<ILayerProvider^> ^result = gcnew List<ILayerProvider^>();
			for each (String ^directory in _layerProviderDirectories)
			{
				for each (String ^file in System::IO::Directory::GetFiles(directory, "*.dll", System::IO::SearchOption::AllDirectories))
				{
					if (file->Contains("Interop"))
					{
						continue;
					}
					if (System::IO::Path::GetFileName(file) == "TopoGraphicxGIS.dll")
					{
						continue; // If they forget to turn "copy local" to false.
					}

					asm_Renamed = System::Reflection::Assembly::LoadFrom(file);
					try
					{
						CoClassList = asm_Renamed->GetTypes();
						for each (Type ^CoClass in CoClassList)
						{
							InfcList = CoClass->GetInterfaces();

							for each (Type ^Infc in InfcList)
							{

								try
								{
									Object ^obj = asm_Renamed->CreateInstance(CoClass->FullName);
									ILayerProvider ^dp = dynamic_cast<ILayerProvider^>(obj);
									if (dp != nullptr)
									{
										_layerProviders->Add(dp);
										result->Add(dp);
									}
								}
								catch (...)
								{
									// this object didn't work, but keep looking
								}

							}
						}
					}
					catch (...)
					{
						// We will fail frequently.
					}
				}
			}
			OnProvidersLoaded(result);
			return result;

		}

		List<ILayerProvider^> ^LayerManager::LoadProvidersFromAssembly(String ^filename)
		{

			array<Type^> ^CoClassList;
			array<Type^> ^InfcList;
			System::Reflection::Assembly ^asm_Renamed;
			List<ILayerProvider^> ^result = gcnew List<ILayerProvider^>();
			if (System::IO::Path::GetExtension(filename) != ".dll")
			{
				return result;
			}
			if (filename->Contains("Interop"))
			{
				return result;
			}

			asm_Renamed = System::Reflection::Assembly::LoadFrom(filename);
			try
			{
				CoClassList = asm_Renamed->GetTypes();
				for each (Type ^CoClass in CoClassList)
				{
					InfcList = CoClass->GetInterfaces();

					for each (Type ^Infc in InfcList)
					{

						try
						{
							Object ^obj = asm_Renamed->CreateInstance(CoClass->FullName);
							ILayerProvider ^dp = dynamic_cast<ILayerProvider^>(obj);
							if (dp != nullptr)
							{
								_layerProviders->Add(dp);
								result->Add(dp);
							}
						}
						catch (...)
						{
							// this object didn't work, but keep looking
						}

					}
				}
			}
			catch (...)
			{
				// We will fail frequently.
			}

			OnProvidersLoaded(result);
			return result;
		}
	}
}
