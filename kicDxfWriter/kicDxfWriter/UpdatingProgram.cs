//
using System;
using System.Collections;
using System.Collections.Generic;
using System.ComponentModel;
using System.Diagnostics;
using System.Globalization;
using System.IO;
using System.IO.Compression;
using System.IO.Pipes;
using System.Net;
using System.Linq;
using System.Text;
using System.Text.RegularExpressions;
using System.Threading;
using System.Threading.Tasks;
using System.Windows.Forms;
using System.Xml;

namespace UpdateLib
{
    public class SWUpdateManager
    {
        private static SWUpdateManager instance = null;
        private static object syncRoot = new Object();

        public static SWUpdateManager GetInstance
        {
            get
            {
                if (instance == null)
                {
                    lock (syncRoot)
                    {
                        if (instance == null)    // for multi threading
                            instance = new SWUpdateManager();
                    }
                }
                return instance;
            }
        }

        // This is to show a caller program a information what's the lasted.
        // It is not necessary if you don't want. 
        private String mLastUpdateDateTime;
        public String LastUpdateDateTime 
        {
            get
            {
                if (String.IsNullOrEmpty(mLastUpdateDateTime))
                {
                    String strUpdateLogFilePath = String.Format
                      ("{0}\\SWUpdate\\SWUpdate.log", Application.StartupPath);
                    try
                    {
                        String[] strLines = File.ReadAllLines(strUpdateLogFilePath);
                        for (int i = strLines.Length - 1; i >= 0; i--)
                        {
                            if (!String.IsNullOrEmpty(strLines[i]))
                            {
                                mLastUpdateDateTime = strLines[i];
                                break;
                            }
                        }
                    }
                    catch (Exception){ }
                }

                return mLastUpdateDateTime;
            } 
            set
            {
                mLastUpdateDateTime = value;
            }
        }

        // you can only process one at a time.
        private ManualResetEvent mEventCanReceive;
        private PipeClient mPipeClient;

        // this is a thread checking out whether updated file is uploaded.
        private Thread mThreadSWUpdate;

        // singleton pattern's constructor must be hidden.
        private SWUpdateManager()
        {
            mEventCanReceive = new ManualResetEvent(true);
            mPipeClient = null;
            mThreadSWUpdate = null;
        }

        // the caller program will call this function.
        public void StartCheckNewVersion()
        {
            // If there's another thread ran before, stop it.
            StopCheckNewVersion();

            ThreadStart ts = new ThreadStart(threadMain);
            mThreadSWUpdate = new Thread(ts);
            mThreadSWUpdate.Name = "Checking Update Version Thread";
            mThreadSWUpdate.Start();
        }

        // if the caller program is closing, it will call this function.
        public void StopCheckNewVersion()
        {
            if (mThreadSWUpdate != null)
            {
                mThreadSWUpdate.Abort();
                mThreadSWUpdate = null;
            }
        }

        private int LastIndexFromBytes(List<byte> srcBuffer, byte[] patternArray)
        {
            int idxResult = -1;

            int nLen = -1;
            if (patternArray != null)
            {
                nLen = patternArray.Length;

                if (nLen > 0 &&
                    srcBuffer.Count >= nLen)
                {
                    // reverse search
                    for (int i = srcBuffer.Count - nLen; i >= 0 ; i--)
                    {
                        byte[] byteExtractFromBuffer = srcBuffer.Skip(i).Take(nLen).ToArray();

                        if (byteExtractFromBuffer.SequenceEqual(patternArray))
                        {
                            // finded
                            idxResult = i;
                            break;
                        }
                    }
                }
            }

            return idxResult;
        }

        public void ServerUpdateFileCheck()
        {
            if (mEventCanReceive.WaitOne(1))
            {
                try
                {
                    String strUrl = "[ftp server address]";
                    String strDirectory = [key directory what I mentioned in my previous post];
                    String strFullDirectory = "";

                    if (String.IsNullOrEmpty(strUrl) || String.IsNullOrEmpty(strDirectory))
                        return;

                    strUrl = strUrl.Replace("\\", "/");
                    if (!strUrl.EndsWith("/")) strUrl += "/";

                    strDirectory = strDirectory.Replace("\\", "/");
                    if (!strDirectory.EndsWith("/")) strDirectory += "/";

                    strFullDirectory = String.Format("{0}SWUpdate/{1}", strUrl, strDirectory);

                    byte[] byteOrderMarkUtf8 = Encoding.UTF8.GetPreamble();
                    String strResultData = "";
                    using (WebClient webClient = new WebClient())
                    {
                        webClient.Headers.Add("user-agent", 
                           "Mozilla/4.0 (compatible; MSIE 6.0; Windows NT 5.2; 
                            .NET CLR 1.0.3705;)");

                        Stream base_stream = webClient.OpenRead(
                            String.Format("{0}UpdateList.xml", strFullDirectory));

                        StreamReader reader = new StreamReader(base_stream, Encoding.UTF8);
                        strResultData = reader.ReadToEnd();

                        // remove utf8 bom
                        List<byte> lstBytesResultData = Encoding.UTF8.GetBytes
                                                        (strResultData).ToList();
                        int nStartIdx = IndexFromBytes(lstBytesResultData, byteOrderMarkUtf8);
                        if (nStartIdx != -1)
                        {
                            byte[] bytesResultData = lstBytesResultData.Skip
                                   (nStartIdx + byteOrderMarkUtf8.Length).ToArray();
                            strResultData = Encoding.UTF8.GetString(bytesResultData);
                        }
                    }

                    if (!String.IsNullOrEmpty(strResultData))
                    {
                        XmlDocument xDoc = new XmlDocument();
                        xDoc.LoadXml(strResultData);

                        if (xDoc != null)
                        {
                            XmlNode xRootNode = xDoc.DocumentElement;
                            XmlNamespaceManager ns = new XmlNamespaceManager(xDoc.NameTable);

                            if (xRootNode.Attributes != null && 
                                    xRootNode.Attributes["update"] != null)
                            {
                                String strRoot = Application.StartupPath;
                                if (!strRoot.EndsWith("\\")) strRoot += "\\";

                                String strUpdate = xRootNode.Attributes["update"].Value;
                                String strExtractRootPath = 
                                    String.Format("{0}\\SWUpdate\\{1}", strRoot, strUpdate);

                                bool shouldUpdate = true;
                                String strUpdateLogFilePath = 
                                    String.Format("{0}\\SWUpdate\\SWUpdate.log", 
                                    Application.StartupPath);

                                try
                                {
                                    String strline;
                                    using (StreamReader sr = 
                                    new StreamReader(strUpdateLogFilePath, Encoding.UTF8))
                                    {
                                        while ((strline = sr.ReadLine()) != null)
                                        {
                                            if (strline.Equals(strUpdate, 
                                                StringComparison.OrdinalIgnoreCase))
                                            {
                                                shouldUpdate = false;
                                                break;
                                            }
                                        }
                                    }
                                }
                                catch (Exception ex)
                                {
                                    Debug.WriteLine(ex.ToString());
                                }

                                if (shouldUpdate)
                                {
                                    if (Directory.Exists(strExtractRootPath))
                                    {
                                        // remove existed directory
                                        DirectoryInfo dir = new DirectoryInfo
                                                            (strExtractRootPath);
                                        FileInfo[] files = dir.GetFiles("*.*", 
                                                       SearchOption.AllDirectories);

                                        foreach (System.IO.FileInfo file in files)
                                            file.Attributes = FileAttributes.Normal;

                                        Directory.Delete(strExtractRootPath, true);
                                    }

                                    // create directory
                                    Directory.CreateDirectory(strExtractRootPath);

                                    // start downloading
                                    WebClient downloadWebClient = new WebClient();
                                    downloadWebClient.Headers.Add("user-agent", 
                                          "Mozilla/4.0 (compatible; MSIE 6.0; 
                                           Windows NT 5.2; .NET CLR 1.0.3705;)");
                                    downloadWebClient.DownloadFileCompleted += 
                                           webClient_DownloadFileCompleted;

                                    String strDownloadFilePath = String.Format
                                       ("{0}\\UpdateArchive.zip", strExtractRootPath);

                                    downloadWebClient.QueryString.Add("updateTime", strUpdate);
                                    downloadWebClient.DownloadFileAsync(
                                        new Uri(String.Format("{0}UpdateArchive.zip", 
                                                strFullDirectory)),
                                        strDownloadFilePath
                                    );
                                }
                                else
                                {
                                    Debug.WriteLine("There's no file to update");
                                }
                            }
                        }
                        else
                        {
                            Debug.WriteLine("Xml fail");
                        }
                    }
                    CheckFileDate(DateTime.Now);

                    Debug.WriteLine("Complete checking");
                }
                catch (Exception e)
                {
                    Debug.WriteLine(e.ToString());
                }
            }
            else
            {
                Debug.WriteLine("Wait until previous work's done");
            }
        }

        // updater.exe program execution.
        private void UpdateProc(String strExtractTime)
        {
            try
            {
                String strFilePath = String.Format("{0}\\{1}.exe", 
                                     Application.StartupPath, "Updater");

                Process.Start(strFilePath);
                Thread.Sleep(1000);

                mPipeClient = new PipeClient();

                Process pc = Process.GetCurrentProcess();
                String strFileName = pc.ProcessName;
                int nProcId = pc.Id;

                String strPipeMsg = String.Format("UPDATE||{0}||{1}||{2}", 
                                    strFileName, nProcId, strExtractTime);
                mPipeClient.Send(
                    strPipeMsg, "Updater");
            }
            catch (IOException ex)
            {
                Debug.WriteLine(ex.ToString());
            }
        }
        
        private void webClient_DownloadFileCompleted(object sender, AsyncCompletedEventArgs e)
        {
            Debug.WriteLine("Completing downloading");

            try
            {
                String strRoot = Application.StartupPath;

                String strExtractTime = 
                   ((System.Net.WebClient)(sender)).QueryString["updateTime"];
                String strUpdateArchivePath = String.Format(
                    "{0}\\SWUpdate\\{1}\\UpdateArchive.zip",
                    strRoot,
                    strExtractTime);
                String strExtractRootPath = Path.GetDirectoryName(strUpdateArchivePath);

                String strNewFilesPath = strExtractRootPath + "\\NEW";
                if (!Directory.Exists(strNewFilesPath)) 
                        Directory.CreateDirectory(strNewFilesPath);

                String strBackupFilesPath = strExtractRootPath + "\\BACKUP";

                ArrayList aryArchiveList = new ArrayList();

                mEventCanReceive.Reset();
                using (ZipArchive archive = ZipFile.Open
                       (strUpdateArchivePath, ZipArchiveMode.Update))
                {
                    // Unarchive in the "NEW" folder
                    archive.ExtractToDirectory(strNewFilesPath);

                    foreach (ZipArchiveEntry file in archive.Entries)
                        aryArchiveList.Add(file.FullName);
                }
                mEventCanReceive.Set();

                // "Backup previous files in the "BACKUP" folder
                foreach (String strfile in aryArchiveList)
                {
                    string curFilePath = Path.Combine(strRoot, strfile);
                    if (File.Exists(curFilePath))
                    {
                        string copyToPath = String.Format("{0}\\{1}", 
                                            strBackupFilesPath, strfile);
                        string copyToDirPath = Path.GetDirectoryName(copyToPath);
                        if (!Directory.Exists(copyToDirPath)) 
                                 Directory.CreateDirectory(copyToDirPath);

                        File.Copy(curFilePath, copyToPath);
                    }
                }

                // start update
                UpdateProc(strExtractTime);
            }
            catch(Exception ex)
            {
                Debug.WriteLine(ex.ToString());
            }
        }

        private void threadMain()
        {
            Thread.Sleep(5000);

            Debug.WriteLine(String.Format("'{0}' Start", Thread.CurrentThread.Name));

            bool bAbort = false;
            while (!bAbort)
            {
                try
                {
                    ServerUpdateFileCheck();

                    // every 30 seconds
                    for (int i = 0; i < 30; i++) Thread.Sleep(60 * 1000);
                }
                catch (ThreadAbortException)
                {
                    bAbort = true;
                    Thread.ResetAbort();
                }
                catch (System.Exception ex)
                {
                    Debug.WriteLine(ex.ToString());

                    for (int i = 0; i < 60; i++) Thread.Sleep(60 * 1000);
                }
            }

            Debug.WriteLine(String.Format("'{0}' Ended", Thread.CurrentThread.Name));
        }

        private void CheckFileDate(DateTime curDate)
        {
            String strCurDir = String.Format("{0}\\SWUpdate\\", Application.StartupPath);
            if (!Directory.Exists(strCurDir)) Directory.CreateDirectory(strCurDir);

            String[] dirPaths = Directory.GetDirectories(strCurDir);
            if (dirPaths.Length <= 0) return;

            foreach (String strDir in dirPaths)
            {
                DirectoryInfo dir = new DirectoryInfo(strDir);
                
                DateTime fileDt;
                if (DateTime.TryParseExact(dir.Name, "yyyyMMddHHmmss", CultureInfo.InvariantCulture, DateTimeStyles.None, out fileDt))
                {
                    TimeSpan ts = curDate.Subtract(fileDt);
                    if ((int)ts.TotalDays > 1)
                    {
                        // Removing directory downloading before
                        
                        try
                        {
                            // If the file is set to readonly, we must remove that priviliges to remove
                            FileInfo[] files = dir.GetFiles("*.*", SearchOption.AllDirectories);

                            foreach (System.IO.FileInfo file in files)
                                file.Attributes = FileAttributes.Normal;
                            
                            // remove
                            Directory.Delete(strDir, true);
                        }
                        catch (Exception e)
                        {
                            Debug.WriteLine(e.ToString());
                        }
                    }
                }
            }
        }
    }

    public class PipeClient
    {
        public void Send(string SendStr, string PipeName, int TimeOut = 1000)
        {
            try
            {
                NamedPipeClientStream pipeStream = new NamedPipeClientStream(".", PipeName, PipeDirection.Out, PipeOptions.Asynchronous);
                pipeStream.Connect(TimeOut);

                Debug.WriteLine(String.Format("'{0}' connected", PipeName));

                byte[] _buffer = Encoding.UTF8.GetBytes(SendStr);
                pipeStream.BeginWrite(_buffer, 0, _buffer.Length, AsyncSend, pipeStream);
            }
            catch (Exception oEX)
            {
                Debug.WriteLine(oEX.ToString());
            }
        }

        private void AsyncSend(IAsyncResult iar)
        {
            try
            {
                NamedPipeClientStream pipeStream = (NamedPipeClientStream)iar.AsyncState;

                pipeStream.EndWrite(iar);
                pipeStream.Flush();
                pipeStream.Close();
                pipeStream.Dispose();
            }
            catch (Exception oEX)
            {
                Debug.WriteLine(oEX.ToString());
            }
        }
    }
}

//

//
//

//
//