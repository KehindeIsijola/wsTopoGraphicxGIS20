namespace kicDxfWriter
{
    partial class SwapForm
    {
        /// <summary>
        /// Required designer variable.
        /// </summary>
        private System.ComponentModel.IContainer components = null;

        /// <summary>
        /// Clean up any resources being used.
        /// </summary>
        /// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
        protected override void Dispose(bool disposing)
        {
            if (disposing && (components != null))
            {
                components.Dispose();
            }
            base.Dispose(disposing);
        }

        #region Windows Form Designer generated code

        /// <summary>
        /// Required method for Designer support - do not modify
        /// the contents of this method with the code editor.
        /// </summary>
        private void InitializeComponent()
        {
            this.textBoxFirstRow = new System.Windows.Forms.TextBox();
            this.textBoxLastRow = new System.Windows.Forms.TextBox();
            this.textBoxColumn1 = new System.Windows.Forms.TextBox();
            this.textBoxColumn2 = new System.Windows.Forms.TextBox();
            this.label1 = new System.Windows.Forms.Label();
            this.label2 = new System.Windows.Forms.Label();
            this.label3 = new System.Windows.Forms.Label();
            this.label4 = new System.Windows.Forms.Label();
            this.btnFirstRow = new System.Windows.Forms.Button();
            this.btnLastRow = new System.Windows.Forms.Button();
            this.btnFirstColumn = new System.Windows.Forms.Button();
            this.btn2ndColumn = new System.Windows.Forms.Button();
            this.btnOK = new System.Windows.Forms.Button();
            this.btnCancel = new System.Windows.Forms.Button();
            this.btnSwap = new System.Windows.Forms.Button();
            this.SuspendLayout();
            // 
            // textBoxFirstRow
            // 
            this.textBoxFirstRow.Location = new System.Drawing.Point(133, 82);
            this.textBoxFirstRow.Name = "textBoxFirstRow";
            this.textBoxFirstRow.Size = new System.Drawing.Size(100, 20);
            this.textBoxFirstRow.TabIndex = 0;
            this.textBoxFirstRow.TextChanged += new System.EventHandler(this.TextBoxFirstRow_TextChanged);
            // 
            // textBoxLastRow
            // 
            this.textBoxLastRow.Location = new System.Drawing.Point(133, 134);
            this.textBoxLastRow.Name = "textBoxLastRow";
            this.textBoxLastRow.Size = new System.Drawing.Size(100, 20);
            this.textBoxLastRow.TabIndex = 1;
            this.textBoxLastRow.TextChanged += new System.EventHandler(this.TextBoxLastRow_TextChanged);
            // 
            // textBoxColumn1
            // 
            this.textBoxColumn1.Location = new System.Drawing.Point(133, 189);
            this.textBoxColumn1.Name = "textBoxColumn1";
            this.textBoxColumn1.Size = new System.Drawing.Size(100, 20);
            this.textBoxColumn1.TabIndex = 2;
            this.textBoxColumn1.TextChanged += new System.EventHandler(this.TextBoxColumn1_TextChanged);
            // 
            // textBoxColumn2
            // 
            this.textBoxColumn2.Location = new System.Drawing.Point(133, 251);
            this.textBoxColumn2.Name = "textBoxColumn2";
            this.textBoxColumn2.Size = new System.Drawing.Size(100, 20);
            this.textBoxColumn2.TabIndex = 3;
            this.textBoxColumn2.TextChanged += new System.EventHandler(this.TextBoxColumn2_TextChanged);
            // 
            // label1
            // 
            this.label1.AutoSize = true;
            this.label1.Location = new System.Drawing.Point(30, 82);
            this.label1.Name = "label1";
            this.label1.Size = new System.Drawing.Size(51, 13);
            this.label1.TabIndex = 4;
            this.label1.Text = "First Row";
            // 
            // label2
            // 
            this.label2.AutoSize = true;
            this.label2.Location = new System.Drawing.Point(33, 134);
            this.label2.Name = "label2";
            this.label2.Size = new System.Drawing.Size(52, 13);
            this.label2.TabIndex = 5;
            this.label2.Text = "Last Row";
            // 
            // label3
            // 
            this.label3.AutoSize = true;
            this.label3.Location = new System.Drawing.Point(33, 189);
            this.label3.Name = "label3";
            this.label3.Size = new System.Drawing.Size(54, 13);
            this.label3.TabIndex = 6;
            this.label3.Text = "Column  1";
            // 
            // label4
            // 
            this.label4.AutoSize = true;
            this.label4.Location = new System.Drawing.Point(36, 251);
            this.label4.Name = "label4";
            this.label4.Size = new System.Drawing.Size(51, 13);
            this.label4.TabIndex = 7;
            this.label4.Text = "Column 2";
            // 
            // btnFirstRow
            // 
            this.btnFirstRow.Location = new System.Drawing.Point(297, 82);
            this.btnFirstRow.Name = "btnFirstRow";
            this.btnFirstRow.Size = new System.Drawing.Size(95, 23);
            this.btnFirstRow.TabIndex = 8;
            this.btnFirstRow.Text = "Pick First Row";
            this.btnFirstRow.UseVisualStyleBackColor = true;
            this.btnFirstRow.Click += new System.EventHandler(this.BtnFirstRow_Click);
            // 
            // btnLastRow
            // 
            this.btnLastRow.Location = new System.Drawing.Point(297, 134);
            this.btnLastRow.Name = "btnLastRow";
            this.btnLastRow.Size = new System.Drawing.Size(95, 23);
            this.btnLastRow.TabIndex = 9;
            this.btnLastRow.Text = "Pick Last Row";
            this.btnLastRow.UseVisualStyleBackColor = true;
            this.btnLastRow.Click += new System.EventHandler(this.BtnLastRow_Click);
            // 
            // btnFirstColumn
            // 
            this.btnFirstColumn.Location = new System.Drawing.Point(297, 185);
            this.btnFirstColumn.Name = "btnFirstColumn";
            this.btnFirstColumn.Size = new System.Drawing.Size(95, 23);
            this.btnFirstColumn.TabIndex = 10;
            this.btnFirstColumn.Text = "Pick Column 1";
            this.btnFirstColumn.UseVisualStyleBackColor = true;
            this.btnFirstColumn.Click += new System.EventHandler(this.BtnFirstColumn_Click);
            // 
            // btn2ndColumn
            // 
            this.btn2ndColumn.Location = new System.Drawing.Point(297, 247);
            this.btn2ndColumn.Name = "btn2ndColumn";
            this.btn2ndColumn.Size = new System.Drawing.Size(106, 23);
            this.btn2ndColumn.TabIndex = 11;
            this.btn2ndColumn.Text = "Pick Column 2";
            this.btn2ndColumn.UseVisualStyleBackColor = true;
            this.btn2ndColumn.Click += new System.EventHandler(this.Btn2ndColumn_Click);
            // 
            // btnOK
            // 
            this.btnOK.Location = new System.Drawing.Point(331, 290);
            this.btnOK.Name = "btnOK";
            this.btnOK.Size = new System.Drawing.Size(75, 23);
            this.btnOK.TabIndex = 12;
            this.btnOK.Text = "Ok";
            this.btnOK.UseVisualStyleBackColor = true;
            this.btnOK.Click += new System.EventHandler(this.BtnOK_Click);
            // 
            // btnCancel
            // 
            this.btnCancel.Location = new System.Drawing.Point(242, 289);
            this.btnCancel.Name = "btnCancel";
            this.btnCancel.Size = new System.Drawing.Size(75, 23);
            this.btnCancel.TabIndex = 13;
            this.btnCancel.Text = "Cancel";
            this.btnCancel.UseVisualStyleBackColor = true;
            this.btnCancel.Click += new System.EventHandler(this.BtnCancel_Click);
            // 
            // btnSwap
            // 
            this.btnSwap.Location = new System.Drawing.Point(297, 26);
            this.btnSwap.Name = "btnSwap";
            this.btnSwap.Size = new System.Drawing.Size(95, 23);
            this.btnSwap.TabIndex = 14;
            this.btnSwap.Text = "Swap Columns";
            this.btnSwap.UseVisualStyleBackColor = true;
            this.btnSwap.Click += new System.EventHandler(this.BtnSwap_Click);
            // 
            // SwapForm
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 13F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.ClientSize = new System.Drawing.Size(484, 334);
            this.Controls.Add(this.btnSwap);
            this.Controls.Add(this.btnCancel);
            this.Controls.Add(this.btnOK);
            this.Controls.Add(this.btn2ndColumn);
            this.Controls.Add(this.btnFirstColumn);
            this.Controls.Add(this.btnLastRow);
            this.Controls.Add(this.btnFirstRow);
            this.Controls.Add(this.label4);
            this.Controls.Add(this.label3);
            this.Controls.Add(this.label2);
            this.Controls.Add(this.label1);
            this.Controls.Add(this.textBoxColumn1);
            this.Controls.Add(this.textBoxColumn2);
            this.Controls.Add(this.textBoxLastRow);
            this.Controls.Add(this.textBoxFirstRow);
            this.Name = "SwapForm";
            this.Text = "Swap items of two Columns";
            this.Load += new System.EventHandler(this.SwapForm_Load);
            this.ResumeLayout(false);
            this.PerformLayout();

        }

        #endregion

        public System.Windows.Forms.TextBox textBoxFirstRow;
        public System.Windows.Forms.TextBox textBoxLastRow;
        public System.Windows.Forms.TextBox textBoxColumn1;
        public System.Windows.Forms.TextBox textBoxColumn2;
        private System.Windows.Forms.Label label1;
        private System.Windows.Forms.Label label2;
        private System.Windows.Forms.Label label3;
        private System.Windows.Forms.Label label4;
        private System.Windows.Forms.Button btnFirstRow;
        private System.Windows.Forms.Button btnLastRow;
        private System.Windows.Forms.Button btnFirstColumn;
        private System.Windows.Forms.Button btn2ndColumn;
        private System.Windows.Forms.Button btnOK;
        private System.Windows.Forms.Button btnCancel;
        private System.Windows.Forms.Button btnSwap;
    }
}