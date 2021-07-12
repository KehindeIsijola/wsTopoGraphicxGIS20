#include "DataManager.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::IO;
using namespace System::Reflection;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::PluginInterfaces;

namespace TopoGraphicxGIS
{
	namespace Components
	{

		IContainer ^DataManager::Components::get()
		{
			return components;
		}

		IDataManager ^DataManager::DefaultDataManager::get()
		{
			if (_defaultDataManager == nullptr)
			{
				_defaultDataManager = gcnew DataManager();
			}
			return _defaultDataManager;
		}

		void DataManager::DefaultDataManager::set(IDataManager ^value)
		{
			_defaultDataManager = value;
		}

		bool DataManager::DefaultDirectoryAdded::get()
		{
			return _defaultDirectoryAdded;
		}

		DataManager::DataManager()
		{
			Configure();
		}

		void DataManager::Configure()
		{
			InitializeComponent();
			_defaultDataManager = this;
			_dataProviders = gcnew List<IDataProvider^>();
			_dataProviders->Add(gcnew ShapefileDataProvider()); // .shp files
			_dataProviders->Add(gcnew BinaryRasterProvider()); // .bgd files
			_dataProviders->Add(gcnew DotNetImageProvider()); // simple image files supported by dot net.
			_preferredProviders = gcnew Dictionary<String^, IDataProvider^>();
			_dataProviderDirectories = gcnew List<String^>();


		}

		void DataManager::LoadDefaultDirectories()
		{

			String ^path = Path::GetDirectoryName(Application::ExecutablePath) + Path::DirectorySeparatorChar + "Plugins";
			if (!Directory::Exists(path))
			{
				return;
			}
			OperatingSystem ^os = Environment::OSVersion;

			if (os->Platform != PlatformID::Unix)
			{
				for each (auto s in Directory::GetDirectories(path))
				{
					_dataProviderDirectories->Add(s);
				}
				LoadProvidersFromDirectories();
			}
			_defaultDirectoryAdded = true;
		}

		IFeatureSet ^DataManager::CreateVector(String ^filename, FeatureTypes ^featureType)
		{
			return CreateVector(filename, featureType, _progressHandler);
		}

		IFeatureSet ^DataManager::CreateVector(String ^filename, FeatureTypes ^featureType, IProgressHandler ^progHandler)
		{
			// To Do: Add Customization that allows users to specify which plugins to use in priority order.
			IFeatureSet ^result;

			// First check for the extension in the preferred plugins list

			String ^ext = Path::GetExtension(filename);
			if (_preferredProviders->ContainsKey(ext))
			{
				VectorProvider ^vp = dynamic_cast<VectorProvider^>(_preferredProviders[ext]);
				if (vp != nullptr)
				{
					result = vp->CreateNew(filename, featureType, true, progHandler);
					if (result != nullptr)
					{
						return result;
					}
				}
				// if we get here, we found the provider, but it did not succeed in opening the file.
			}

			// Then check the general list of developer specified providers... but not the directory providers

			for each (IDataProvider ^dp in _dataProviders)
			{
				if (GetSupportedExtensions(dp->DialogReadFilter)->Contains(ext))
				{
					VectorProvider ^vp = dynamic_cast<VectorProvider^>(dp);
					if (vp != nullptr)
					{
						// attempt to open with the filename.
						result = vp->CreateNew(filename, featureType, true, progHandler);
						if (result != nullptr)
						{
							return result;
						}
					}
				}
			}
			MessageBox::Show(MessageStrings::FileTypeNotSupported);
			return nullptr;
		}

		List<String^> ^DataManager::GetSupportedExtensions(String ^DialogFilter)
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

		DataFormats DataManager::GetFileFormat(String ^filename)
		{
			String ^ext = Path::GetExtension(filename);
			for each (IDataProvider ^dp in _dataProviders)
			{
				if (GetSupportedExtensions(dp->DialogReadFilter)->Contains(ext))
				{
					VectorProvider ^vp = dynamic_cast<VectorProvider^>(dp);
					if (vp != nullptr)
					{
						return DataFormats::Vector;
					}
					IRasterProvider ^rp = dynamic_cast<IRasterProvider^>(dp);
					if (rp != nullptr)
					{
						return DataFormats::Raster;
					}
					IImageDataProvider ^ip = dynamic_cast<IImageDataProvider^>(dp);
					if (ip != nullptr)
					{
						return DataFormats::Image;
					}
					return DataFormats::Custom;
				}
			}
			return DataFormats::Custom;
		}

		FeatureTypes ^DataManager::GetFeatureType(String ^filename)
		{
			String ^ext = Path::GetExtension(filename);
			if (GetFileFormat(filename) != DataFormats::Vector)
			{
				return FeatureTypes::Unspecified;
			}
			for each (IDataProvider ^dp in _dataProviders)
			{
				if (GetSupportedExtensions(dp->DialogReadFilter)->Contains(ext))
				{
					VectorProvider ^vp = dynamic_cast<VectorProvider^>(dp);
					if (vp == nullptr)
					{
						continue;
					}
					return vp->GetFeatureType(filename);
				}
			}
			return FeatureTypes::Unspecified;
		}

		IRaster ^DataManager::OpenRaster()
		{
			OpenFileDialog ^ofd = gcnew OpenFileDialog();
			ofd->Filter = RasterReadFilter;
			if (ofd->ShowDialog() != DialogResult::OK)
			{
				return nullptr;
			}
			return dynamic_cast<IRaster^>(OpenFile(ofd->FileName, LoadInRam, ProgressHandler));
		}

		IRaster ^DataManager::OpenRaster(String ^filename)
		{
			return dynamic_cast<IRaster^>(OpenFile(filename, true, ProgressHandler));
		}

		IRaster ^DataManager::OpenRaster(String ^filename, bool inRam, IProgressHandler ^prog)
		{
			return dynamic_cast<IRaster^>(OpenFile(filename, inRam, prog));
		}

		IFeatureSet ^DataManager::OpenVector(String ^filename, bool inRam, IProgressHandler ^prog)
		{
			return dynamic_cast<IFeatureSet^>(OpenFile(filename, inRam, prog));
		}

		IFeatureSet ^DataManager::OpenVector()
		{
			OpenFileDialog ^ofd = gcnew OpenFileDialog();
			ofd->Filter = VectorReadFilter;
			if (ofd->ShowDialog() != DialogResult::OK)
			{
				return nullptr;
			}
			return dynamic_cast<IFeatureSet^>(OpenFile(ofd->FileName, LoadInRam, ProgressHandler));
		}

		IImageData ^DataManager::OpenImage()
		{
			OpenFileDialog ^ofd = gcnew OpenFileDialog();
			ofd->Filter = ImageReadFilter;
			if (ofd->ShowDialog() != DialogResult::OK)
			{
				return nullptr;
			}
			return dynamic_cast<IImageData^>(OpenFile(ofd->FileName, LoadInRam, ProgressHandler));
		}

		IImageData ^DataManager::OpenImage(String ^filename)
		{
			return dynamic_cast<IImageData^>(OpenFile(filename, LoadInRam, ProgressHandler));
		}

		IImageData ^DataManager::OpenImage(String ^filename, IProgressHandler ^progressHandler)
		{
			return dynamic_cast<IImageData^>(OpenFile(filename, LoadInRam, progressHandler));
		}

		IDataSet ^DataManager::OpenFile()
		{
			OpenFileDialog ^ofd = gcnew OpenFileDialog();
			ofd->Filter = DialogReadFilter;
			if (ofd->ShowDialog() != DialogResult::OK)
			{
				return nullptr;
			}
			return OpenFile(ofd->FileName, LoadInRam, ProgressHandler);
		}

		List<IDataSet^> ^DataManager::OpenFiles()
		{
			List<IDataSet^> ^result = gcnew List<IDataSet^>();
			OpenFileDialog ^ofd = gcnew OpenFileDialog();
			ofd->Multiselect = true;
			ofd->Filter = DialogReadFilter;
			if (ofd->ShowDialog() != DialogResult::OK)
			{
				return nullptr;
			}
			for each (String ^name in ofd->FileNames)
			{
				IDataSet ^ds = OpenFile(name, LoadInRam, ProgressHandler);
				if (ds != nullptr)
				{
					result->Add(ds);
				}

			}
			return result;
		}

		IDataSet ^DataManager::OpenFile(String ^filename)
		{
			return OpenFile(filename, LoadInRam, ProgressHandler);
		}

		IDataSet ^DataManager::OpenFile(String ^filename, bool inRam)
		{
			return OpenFile(filename, inRam, ProgressHandler);
		}

		IDataSet ^DataManager::OpenFile(String ^filename, bool inRam, IProgressHandler ^progressHandler)
		{
			// To Do: Add Customization that allows users to specify which plugins to use in priority order.
			IDataSet ^result;

			// First check for the extension in the preferred plugins list
			filename = filename->ToLower();
			String ^ext = Path::GetExtension(filename)->ToLower();
			if (_preferredProviders->ContainsKey(ext))
			{
				result = _preferredProviders[ext]->Open(filename);
				if (result != nullptr)
				{
					return result;
				}
				// if we get here, we found the provider, but it did not succeed in opening the file.
			}

			// Then check the general list of developer specified providers... but not the directory providers


			for each (IDataProvider ^dp in _dataProviders)
			{
				if (!GetSupportedExtensions(dp->DialogReadFilter)->Contains(ext))
				{
					continue;
				}
				// attempt to open with the filename.
				dp->ProgressHandler = ProgressHandler;
				result = dp->Open(filename);
				if (result != nullptr)
				{
					return result;
				}
			}

			throw gcnew ApplicationException(MessageStrings::FileTypeNotSupported);
		}

		IImageData ^DataManager::CreateImage(String ^filename, int width, int height)
		{
			return CreateImage(filename, width, height, LoadInRam, ProgressHandler);
		}

		IImageData ^DataManager::CreateImage(String ^filename, int width, int height, bool inRam)
		{
			return CreateImage(filename, width, height, inRam, ProgressHandler);
		}

		IImageData ^DataManager::CreateImage(String ^filename, int width, int height, bool inRam, IProgressHandler ^progHandler)
		{
			IImageData ^result;

			// First check for the extension in the preferred plugins list
			filename = filename->ToLower();
			String ^ext = Path::GetExtension(filename);
			if (_preferredProviders->ContainsKey(ext))
			{
				IImageDataProvider ^rp = dynamic_cast<IImageDataProvider^>(_preferredProviders[ext]);
				if (rp != nullptr)
				{
					result = rp->Create(filename, width, height, inRam, progHandler);
					if (result != nullptr)
					{
						return result;
					}
				}

				// if we get here, we found the provider, but it did not succeed in opening the file.
			}

			// Then check the general list of developer specified providers... but not the directory providers

			for each (IDataProvider ^dp in _dataProviders)
			{
				if (GetSupportedExtensions(dp->DialogReadFilter)->Contains(ext))
				{
					IImageDataProvider ^rp = dynamic_cast<IImageDataProvider^>(dp);
					if (rp != nullptr)
					{
						// attempt to open with the filename.
						result = rp->Create(filename, width, height, inRam, progHandler);
						if (result != nullptr)
						{
							return result;
						}
					}
				}
			}

			throw gcnew ApplicationException(MessageStrings::FileTypeNotSupported);
		}

		IRaster ^DataManager::CreateRaster(String ^name, String ^driverCode, int xSize, int ySize, int numBands, Type ^dataType, array<String^> ^options)
		{
			IRaster ^result;

			// First check for the extension in the preferred plugins list
			name = name->ToLower();
			String ^ext = Path::GetExtension(name);
			if (_preferredProviders->ContainsKey(ext))
			{
				IRasterProvider ^rp = dynamic_cast<IRasterProvider^>(_preferredProviders[ext]);
				if (rp != nullptr)
				{
					result = rp->Create(name,driverCode, xSize, ySize, numBands, dataType, options);
					if (result != nullptr)
					{
						return result;
					}
				}

				// if we get here, we found the provider, but it did not succeed in opening the file.
			}

			// Then check the general list of developer specified providers... but not the directory providers

			for each (IDataProvider ^dp in _dataProviders)
			{
				if (GetSupportedExtensions(dp->DialogWriteFilter)->Contains(ext))
				{
					IRasterProvider ^rp = dynamic_cast<IRasterProvider^>(dp);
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

		String ^DataManager::GetDriverFromExtension(String ^extension, String ^dialogWriteFilter)
		{
			array<String^> ^allnames = dialogWriteFilter->Split('|');
			for (int i = 0; i < allnames->Length; i += 2)
			{
				if (allnames[i + 1]->Contains(extension))
				{
					return allnames[i];
				}
			}
			return "";
		}

		List<IDataProvider^> ^DataManager::DataProviders::get()
		{
			return _dataProviders;
		}

		void DataManager::DataProviders::set(List<IDataProvider^> ^value)
		{
			_dataProviders = value;
		}

		List<String^> ^DataManager::DataProviderDirectories::get()
		{
			return _dataProviderDirectories;
		}

		void DataManager::DataProviderDirectories::set(List<String^> ^value)
		{
			_dataProviderDirectories = value;
		}

		String ^DataManager::DialogReadFilter::get()
		{
			// The developer can bypass the default behavior simply by caching something here.
			if (_dialogReadFilter != nullptr)
			{
				return _dialogReadFilter;
			}

			List<String^> ^extensions = gcnew List<String^>();
			List<String^> ^rasterExtensions = gcnew List<String^>();
			List<String^> ^vectorExtensions = gcnew List<String^>();
			List<String^> ^imageExtensions = gcnew List<String^>();

			for each (KeyValuePair<String^, IDataProvider^> ^item in _preferredProviders)
			{
				// we don't have to check for uniqueness here because it is enforced by the HashTable
				extensions->Add(item.Key);
			}

			for each (IDataProvider ^dp in _dataProviders)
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
			String ^result = "All Supported Formats|" + String::Join(";", extensions->ToArray());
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

			for each (KeyValuePair<String^, IDataProvider^> ^item in _preferredProviders)
			{
				// we don't have to check for uniqueness here because it is enforced by the HashTable
				result += "| [" + item.Key + "] - " + item.Value->Name + "| " + item.Key;
			}
			// Now add each of the individual lines, prepended with the provider name
			for each (IDataProvider ^dp in _dataProviders)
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
			_dialogReadFilter = result;
			return result;
		}

		String ^DataManager::DialogWriteFilter::get()
		{
			// Setting this to something overrides the default 
			if (_dialogWriteFilter != nullptr)
			{
				return _dialogWriteFilter;
			}

			List<String^> ^extensions = gcnew List<String^>();
			List<String^> ^rasterExtensions = gcnew List<String^>();
			List<String^> ^vectorExtensions = gcnew List<String^>();
			List<String^> ^imageExtensions = gcnew List<String^>();

			for each (KeyValuePair<String^, IDataProvider^> ^item in _preferredProviders)
			{
				extensions->Add(item.Key);
			}

			for each (IDataProvider ^dp in _dataProviders)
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
			String ^result = "All Supported Formats|" + String::Join(";", extensions->ToArray());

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


			for each (KeyValuePair<String^, IDataProvider^> ^item in _preferredProviders)
			{
				// we don't have to check for uniqueness here because it is enforced by the HashTable
				result += "| [" + item.Key + "] - " + item.Value->Name + "| " + item.Key;
			}

			// Now add each of the individual lines, prepended with the provider name
			for each (IDataProvider ^dp in _dataProviders)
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

		void DataManager::DialogWriteFilter::set(String ^value)
		{
			_dialogWriteFilter = value;
		}

		String ^DataManager::RasterReadFilter::get()
		{
			// The developer can bypass the default behavior simply by caching something here.
			if (_rasterReadFilter != nullptr)
			{
				return _rasterReadFilter;
			}

			List<String^> ^extensions = gcnew List<String^>();


			for each (KeyValuePair<String^, IDataProvider^> ^item in _preferredProviders)
			{
				if (dynamic_cast<IRasterProvider^>(item.Value) != nullptr)
				{
					// we don't have to check for uniqueness here because it is enforced by the HashTable
					extensions->Add(item.Key);
				}
			}

			for each (IDataProvider ^dp in _dataProviders)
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
			String ^result = "Rasters|" + String::Join(";", extensions->ToArray());

			for each (KeyValuePair<String^, IDataProvider^> ^item in _preferredProviders)
			{
				if (dynamic_cast<IRasterProvider^>(item.Value) != nullptr)
				{
					// we don't have to check for uniqueness here because it is enforced by the HashTable
					result += "| [" + item.Key + "] - " + item.Value->Name + "| " + item.Key;
				}
			}
			// Now add each of the individual lines, prepended with the provider name
			for each (IDataProvider ^dp in _dataProviders)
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

		void DataManager::RasterReadFilter::set(String ^value)
		{
			_rasterReadFilter = value;
		}

		String ^DataManager::RasterWriteFilter::get()
		{
			// Setting this to something overrides the default 
			if (_rasterWriteFilter != nullptr)
			{
				return _rasterWriteFilter;
			}

			String ^result = nullptr;
			List<String^> ^extensions = gcnew List<String^>();


			for each (KeyValuePair<String^, IDataProvider^> ^item in _preferredProviders)
			{
				if (dynamic_cast<IRasterProvider^>(item.Value) != nullptr)
				{
					extensions->Add(item.Key);
				}
			}

			for each (IDataProvider ^dp in _dataProviders)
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


			//foreach (KeyValuePair<string, IDataProvider> item in _preferredProviders)
			//{
			//    if (item.Value is IRasterProvider)
			//    {
			//        // we don't have to check for uniqueness here because it is enforced by the HashTable
			//        result += "| [" + item.Key + "] - " + item.Value.Name + "| " + item.Key;
			//    }
			//}


			//// Now add each of the individual lines, prepended with the provider name
			//foreach (IDataProvider dp in _dataProviders)
			//{
			//    string[] formats = dp.DialogWriteFilter.Split('|');
			//    string potentialFormat = null;
			//    for (int i = 0; i < formats.Length; i++)
			//    {
			//        if (i%2 == 0)
			//        {
			//            // For descriptions, prepend the name:
			//            potentialFormat += "|" + dp.Name + " - " + formats[i];
			//        }
			//        else
			//        {
			//            if (_preferredProviders.ContainsKey(formats[i]) == false)
			//            {
			//                if (dp is IRasterProvider)
			//                {
			//                    result += potentialFormat;
			//                    result += "|" + formats[i];
			//                }
			//            }
			//        }
			//    }
			//}

			result += "|All Files (*.*) |*.*";
			return result;
		}

		void DataManager::RasterWriteFilter::set(String ^value)
		{
			_rasterWriteFilter = value;
		}

		String ^DataManager::VectorReadFilter::get()
		{
			// The developer can bypass the default behavior simply by caching something here.
			if (_vectorReadFilter != nullptr)
			{
				return _vectorReadFilter;
			}

			String ^result = nullptr;
			List<String^> ^extensions = gcnew List<String^>();


			for each (KeyValuePair<String^, IDataProvider^> ^item in _preferredProviders)
			{
				if (dynamic_cast<VectorProvider^>(item.Value) != nullptr)
				{
					// we don't have to check for uniqueness here because it is enforced by the HashTable
					extensions->Add(item.Key);
				}
			}

			for each (IDataProvider ^dp in _dataProviders)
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


			for each (KeyValuePair<String^, IDataProvider^> ^item in _preferredProviders)
			{
				if (dynamic_cast<VectorProvider^>(item.Value) != nullptr)
				{
					// we don't have to check for uniqueness here because it is enforced by the HashTable
					result += "| [" + item.Key + "] - " + item.Value->Name + "| " + item.Key;
				}
			}
			// Now add each of the individual lines, prepended with the provider name
			for each (IDataProvider ^dp in _dataProviders)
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

		void DataManager::VectorReadFilter::set(String ^value)
		{
			_vectorReadFilter = value;
		}

		String ^DataManager::VectorWriteFilter::get()
		{
			// Setting this to something overrides the default 
			if (_vectorWriteFilter != nullptr)
			{
				return _vectorWriteFilter;
			}

			List<String^> ^extensions = gcnew List<String^>();


			for each (KeyValuePair<String^, IDataProvider^> ^item in _preferredProviders)
			{
				extensions->Add(item.Key);
			}

			for each (IDataProvider ^dp in _dataProviders)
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
			String ^result = "All Supported Formats|" + String::Join(";", extensions->ToArray());

			if (extensions->Count > 0)
			{
				result += "|Vectors|" + String::Join(";", extensions->ToArray());
			}

			for each (KeyValuePair<String^, IDataProvider^> ^item in _preferredProviders)
			{
				if (dynamic_cast<VectorProvider^>(item.Value) != nullptr)
				{
					// we don't have to check for uniqueness here because it is enforced by the HashTable
					result += "| [" + item.Key + "] - " + item.Value->Name + "| " + item.Key;
				}
			}


			// Now add each of the individual lines, prepended with the provider name
			for each (IDataProvider ^dp in _dataProviders)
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

		void DataManager::VectorWriteFilter::set(String ^value)
		{
			_vectorWriteFilter = value;
		}

		String ^DataManager::ImageReadFilter::get()
		{
			// The developer can bypass the default behavior simply by caching something here.
			if (_imageReadFilter != nullptr)
			{
				return _imageReadFilter;
			}

			String ^result = nullptr;
			List<String^> ^extensions = gcnew List<String^>();


			for each (KeyValuePair<String^, IDataProvider^> ^item in _preferredProviders)
			{
				if (dynamic_cast<IImageDataProvider^>(item.Value) != nullptr)
				{
					// we don't have to check for uniqueness here because it is enforced by the HashTable
					extensions->Add(item.Key);
				}
			}

			for each (IDataProvider ^dp in _dataProviders)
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

			for each (KeyValuePair<String^, IDataProvider^> ^item in _preferredProviders)
			{
				if (dynamic_cast<IImageDataProvider^>(item.Value) != nullptr)
				{
					// we don't have to check for uniqueness here because it is enforced by the HashTable
					result += "| [" + item.Key + "] - " + item.Value->Name + "| " + item.Key;
				}
			}
			// Now add each of the individual lines, prepended with the provider name
			for each (IDataProvider ^dp in _dataProviders)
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

		void DataManager::ImageReadFilter::set(String ^value)
		{
			_imageReadFilter = value;
		}

		String ^DataManager::ImageWriteFilter::get()
		{
			// Setting this to something overrides the default 
			if (_imageWriteFilter != nullptr)
			{
				return _imageWriteFilter;
			}

			String ^result = nullptr;
			List<String^> ^extensions = gcnew List<String^>();


			for each (KeyValuePair<String^, IDataProvider^> ^item in _preferredProviders)
			{
				extensions->Add(item.Key);
			}

			for each (IDataProvider ^dp in _dataProviders)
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


			for each (KeyValuePair<String^, IDataProvider^> ^item in _preferredProviders)
			{
				if (dynamic_cast<IImageDataProvider^>(item.Value) != nullptr)
				{
					// we don't have to check for uniqueness here because it is enforced by the HashTable
					result += "| [" + item.Key + "] - " + item.Value->Name + "| " + item.Key;
				}
			}

			// Now add each of the individual lines, prepended with the provider name
			for each (IDataProvider ^dp in _dataProviders)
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

		void DataManager::ImageWriteFilter::set(String ^value)
		{
			_imageWriteFilter = value;
		}

		bool DataManager::LoadInRam::get()
		{
			return _loadInRam;
		}

		void DataManager::LoadInRam::set(bool value)
		{
			_loadInRam = value;
		}

		Dictionary<String^, IDataProvider^> ^DataManager::PreferredProviders::get()
		{
			return _preferredProviders;
		}

		void DataManager::PreferredProviders::set(Dictionary<String^, IDataProvider^> ^value)
		{
			_preferredProviders = value;
		}

		IProgressHandler ^DataManager::ProgressHandler::get()
		{
			return _progressHandler;
		}

		void DataManager::ProgressHandler::set(IProgressHandler ^value)
		{
			_progressHandler = value;
		}

		void DataManager::OnProvidersLoaded(List<IDataProvider^> ^list)
		{
			DirectoryProvidersLoaded(this, gcnew DataProviders(list));
		}

		void DataManager::InitializeComponent()
		{
			components = gcnew Container();
		}

		List<IDataProvider^> ^DataManager::LoadProvidersFromDirectories()
		{
			Assembly ^asm_Renamed;
			List<IDataProvider^> ^result = gcnew List<IDataProvider^>();
			for each (String ^directory in _dataProviderDirectories)
			{
				for each (String ^file in Directory::GetFiles(directory, "*.dll", SearchOption::AllDirectories))
				{
					if (file->Contains("Interop"))
					{
						continue;
					}
					if (Path::GetFileName(file) == "TopoGraphicxGIS.dll")
					{
						continue; // If they forget to turn "copy local" to false.
					}
					try
					{
						AssemblyName::GetAssemblyName(file);
					}
					catch (BadImageFormatException ^e1)
					{
						System::Diagnostics::Debug::WriteLine("Skipping Non-Dot Net Dll: " + file);
						continue;
					}
					try
					{

						asm_Renamed = Assembly::LoadFrom(file);
						auto attributes = asm_Renamed->GetCustomAttributes(TopoGraphicxGISPluginAssembly::typeid,true);
						if (attributes->Length == 0)
						{
							continue; // don't bother with a dll unless it marks itself as a MW plugin assembly
						}
						array<Type^> ^coClassList = asm_Renamed->GetTypes();
						for each (Type ^coClass in coClassList)
						{
							if (coClass->ContainsGenericParameters || !coClass->IsClass || coClass->IsAbstract)
							{
								continue;
							}
							if (coClass->IsCOMObject && Type::GetType("Mono.Runtime") != nullptr)
							{
								System::Diagnostics::Debug::WriteLine("Mono cannot work with COM objects.");
								break; // if one is a com object, they will all be
							}
							try
							{

								Object ^obj = asm_Renamed->CreateInstance(coClass->FullName);
								IDataProvider ^dp = dynamic_cast<IDataProvider^>(obj);
								if (dp != nullptr)
								{
									_dataProviders->Insert(0, dp);
									result->Insert(0, dp);
								}
							}
							catch (Exception ^ex)
							{
								System::Diagnostics::Debug::WriteLine(ex);
							}

						}
					}
					catch (Exception ^ex)
					{
						System::Diagnostics::Debug::WriteLine(ex);
					}
				}
			}
			_imageReadFilter = nullptr;
			_imageWriteFilter = nullptr;
			_rasterReadFilter = nullptr;
			_rasterWriteFilter = nullptr;
			_vectorReadFilter = nullptr;
			_vectorWriteFilter = nullptr;
			OnProvidersLoaded(result);
			return result;
		}

		List<IDataProvider^> ^DataManager::LoadProvidersFromAssembly(String ^filename)
		{
			List<IDataProvider^> ^result = gcnew List<IDataProvider^>();
			if (Path::GetExtension(filename) != ".dll")
			{
				return result;
			}
			if (filename->Contains("Interop"))
			{
				return result;
			}

			Assembly ^asm_Renamed = Assembly::LoadFrom(filename);
			array<Type^> ^coClassList = asm_Renamed->GetTypes();
			try
			{
				for each (Type ^coClass in coClassList)
				{
					try
					{
						Object ^obj = asm_Renamed->CreateInstance(coClass->FullName);
						IDataProvider ^dp = dynamic_cast<IDataProvider^>(obj);
						if (dp != nullptr)
						{
							_dataProviders->Add(dp);
							result->Insert(0, dp);
						}
					}
					catch (Exception ^ex)
					{
						System::Diagnostics::Debug::WriteLine(ex);
					}
				}
			}
			catch (Exception ^ex)
			{
				System::Diagnostics::Debug::WriteLine(ex);
			}

			OnProvidersLoaded(result);
			return result;
		}
	}
}
