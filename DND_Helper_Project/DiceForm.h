#pragma once

#include "GameService.h"
#include "DiceExpression.h"
#include "GameException.h"
#include <vector>
#include <string>
#include <cstdlib>

namespace DND_Helper_Project
{
    public ref class DiceForm : public System::Windows::Forms::Form
    {
    public:
        DiceForm(GameService* service)
        {
            this->service = service;
            this->ticks = 0;
            this->finalValue = 0;
            this->diceSides = 20;
            InitializeComponent();
            LoadHistory();
        }

    protected:
        ~DiceForm()
        {
            if (components)
            {
                delete components;
            }
        }

    private:
        GameService* service;
        int ticks;
        int finalValue;
        int diceSides;

        System::ComponentModel::Container^ components;

        System::Windows::Forms::Label^ titleLabel;
        System::Windows::Forms::Label^ diceTypeLabel;
        System::Windows::Forms::Label^ resultLabel;
        System::Windows::Forms::Label^ historyLabel;

        System::Windows::Forms::ComboBox^ diceComboBox;
        System::Windows::Forms::Button^ rollButton;
        System::Windows::Forms::Button^ closeButton;
        System::Windows::Forms::ListBox^ historyListBox;
        System::Windows::Forms::Timer^ rollTimer;

    private:
        void InitializeComponent(void)
        {
            this->components = gcnew System::ComponentModel::Container();
            this->titleLabel = gcnew System::Windows::Forms::Label();
            this->diceTypeLabel = gcnew System::Windows::Forms::Label();
            this->resultLabel = gcnew System::Windows::Forms::Label();
            this->historyLabel = gcnew System::Windows::Forms::Label();

            this->diceComboBox = gcnew System::Windows::Forms::ComboBox();
            this->rollButton = gcnew System::Windows::Forms::Button();
            this->closeButton = gcnew System::Windows::Forms::Button();
            this->historyListBox = gcnew System::Windows::Forms::ListBox();
            this->rollTimer = gcnew System::Windows::Forms::Timer(this->components);

            this->SuspendLayout();

            // DiceForm
            this->Text = L"Dice Roller";
            this->ClientSize = System::Drawing::Size(760, 460);
            this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
            this->BackColor = System::Drawing::Color::FromArgb(30, 20, 15);
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
            this->MaximizeBox = false;

            // titleLabel
            this->titleLabel->AutoSize = true;
            this->titleLabel->Text = L"Dice Roller";
            this->titleLabel->Font = gcnew System::Drawing::Font(
                L"Georgia",
                20,
                System::Drawing::FontStyle::Bold
            );
            this->titleLabel->ForeColor = System::Drawing::Color::Gold;
            this->titleLabel->Location = System::Drawing::Point(285, 25);

            // diceTypeLabel
            this->diceTypeLabel->AutoSize = true;
            this->diceTypeLabel->Text = L"Choose dice:";
            this->diceTypeLabel->Font = gcnew System::Drawing::Font(
                L"Georgia",
                11,
                System::Drawing::FontStyle::Bold
            );
            this->diceTypeLabel->ForeColor = System::Drawing::Color::White;
            this->diceTypeLabel->Location = System::Drawing::Point(60, 95);

            // diceComboBox
            this->diceComboBox->Location = System::Drawing::Point(180, 95);
            this->diceComboBox->Size = System::Drawing::Size(180, 24);
            this->diceComboBox->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
            this->diceComboBox->Items->Add(L"d4");
            this->diceComboBox->Items->Add(L"d6");
            this->diceComboBox->Items->Add(L"d8");
            this->diceComboBox->Items->Add(L"d10");
            this->diceComboBox->Items->Add(L"d12");
            this->diceComboBox->Items->Add(L"d20");
            this->diceComboBox->SelectedIndex = 5;
            this->diceComboBox->SelectedIndexChanged += gcnew System::EventHandler(this, &DiceForm::diceComboBox_SelectedIndexChanged);

            // rollButton
            this->rollButton->Text = L"Roll";
            this->rollButton->Size = System::Drawing::Size(160, 45);
            this->rollButton->Location = System::Drawing::Point(110, 160);
            this->rollButton->Font = gcnew System::Drawing::Font(
                L"Georgia",
                10,
                System::Drawing::FontStyle::Bold
            );
            this->rollButton->BackColor = System::Drawing::Color::FromArgb(80, 50, 25);
            this->rollButton->ForeColor = System::Drawing::Color::Gold;
            this->rollButton->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->rollButton->FlatAppearance->BorderColor = System::Drawing::Color::Gold;
            this->rollButton->FlatAppearance->BorderSize = 1;
            this->rollButton->Click += gcnew System::EventHandler(this, &DiceForm::rollButton_Click);

            // closeButton
            this->closeButton->Text = L"Close";
            this->closeButton->Size = System::Drawing::Size(160, 45);
            this->closeButton->Location = System::Drawing::Point(110, 225);
            this->closeButton->Font = gcnew System::Drawing::Font(
                L"Georgia",
                10,
                System::Drawing::FontStyle::Bold
            );
            this->closeButton->BackColor = System::Drawing::Color::FromArgb(80, 50, 25);
            this->closeButton->ForeColor = System::Drawing::Color::Gold;
            this->closeButton->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->closeButton->FlatAppearance->BorderColor = System::Drawing::Color::Gold;
            this->closeButton->FlatAppearance->BorderSize = 1;
            this->closeButton->Click += gcnew System::EventHandler(this, &DiceForm::closeButton_Click);

            // resultLabel
            this->resultLabel->Text = L"Result will appear here";
            this->resultLabel->Font = gcnew System::Drawing::Font(
                L"Georgia",
                14,
                System::Drawing::FontStyle::Bold
            );
            this->resultLabel->ForeColor = System::Drawing::Color::White;
            this->resultLabel->BackColor = System::Drawing::Color::FromArgb(55, 35, 28);
            this->resultLabel->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
            this->resultLabel->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
            this->resultLabel->Location = System::Drawing::Point(55, 305);
            this->resultLabel->Size = System::Drawing::Size(310, 80);

            // historyLabel
            this->historyLabel->AutoSize = true;
            this->historyLabel->Text = L"Roll History";
            this->historyLabel->Font = gcnew System::Drawing::Font(
                L"Georgia",
                12,
                System::Drawing::FontStyle::Bold
            );
            this->historyLabel->ForeColor = System::Drawing::Color::White;
            this->historyLabel->Location = System::Drawing::Point(500, 70);

            // historyListBox
            this->historyListBox->Location = System::Drawing::Point(430, 100);
            this->historyListBox->Size = System::Drawing::Size(270, 290);
            this->historyListBox->BackColor = System::Drawing::Color::FromArgb(55, 35, 28);
            this->historyListBox->ForeColor = System::Drawing::Color::White;
            this->historyListBox->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
            this->historyListBox->Font = gcnew System::Drawing::Font(
                L"Consolas",
                10,
                System::Drawing::FontStyle::Regular
            );

            // rollTimer
            this->rollTimer->Interval = 70;
            this->rollTimer->Tick += gcnew System::EventHandler(this, &DiceForm::rollTimer_Tick);

            this->Controls->Add(this->titleLabel);
            this->Controls->Add(this->diceTypeLabel);
            this->Controls->Add(this->diceComboBox);
            this->Controls->Add(this->rollButton);
            this->Controls->Add(this->closeButton);
            this->Controls->Add(this->resultLabel);
            this->Controls->Add(this->historyLabel);
            this->Controls->Add(this->historyListBox);

            this->ResumeLayout(false);
            this->PerformLayout();
        }

    private:
        void LoadHistory()
        {
            try
            {
                this->historyListBox->Items->Clear();

                std::vector<std::string> history = service->GetDiceRollHistory();

                for (int i = 0; i < (int)history.size(); i++)
                {
                    this->historyListBox->Items->Add(gcnew System::String(history[i].c_str()));
                }
            }
            catch (...)
            {
                System::Windows::Forms::MessageBox::Show(
                    L"Failed to load dice history.",
                    L"Error",
                    System::Windows::Forms::MessageBoxButtons::OK,
                    System::Windows::Forms::MessageBoxIcon::Error
                );
            }
        }

    private:
        System::Void diceComboBox_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e)
        {
            System::String^ selected = this->diceComboBox->SelectedItem->ToString();

            if (selected == "d4") this->diceSides = 4;
            else if (selected == "d6") this->diceSides = 6;
            else if (selected == "d8") this->diceSides = 8;
            else if (selected == "d10") this->diceSides = 10;
            else if (selected == "d12") this->diceSides = 12;
            else this->diceSides = 20;
        }

    private:
        System::Void rollButton_Click(System::Object^ sender, System::EventArgs^ e)
        {
            try
            {
                DiceExpression dice(1, this->diceSides, 0);
                this->finalValue = this->service->RollDice(dice);
                this->ticks = 0;
                this->rollButton->Enabled = false;
                this->resultLabel->Text = L"Rolling...";
                this->rollTimer->Start();
            }
            catch (GameException& ex)
            {
                System::Windows::Forms::MessageBox::Show(
                    gcnew System::String(ex.what()),
                    L"Error",
                    System::Windows::Forms::MessageBoxButtons::OK,
                    System::Windows::Forms::MessageBoxIcon::Error
                );
            }
            catch (...)
            {
                System::Windows::Forms::MessageBox::Show(
                    L"Unexpected error while rolling dice.",
                    L"Error",
                    System::Windows::Forms::MessageBoxButtons::OK,
                    System::Windows::Forms::MessageBoxIcon::Error
                );
            }
        }

    private:
        System::Void rollTimer_Tick(System::Object^ sender, System::EventArgs^ e)
        {
            this->ticks++;

            int temp = (std::rand() % this->diceSides) + 1;
            this->resultLabel->Text = L"Rolling: " + temp.ToString();

            if (this->ticks >= 15)
            {
                this->rollTimer->Stop();
                this->resultLabel->Text = L"Result: " + this->finalValue.ToString();
                this->rollButton->Enabled = true;
                LoadHistory();
            }
        }

    private:
        System::Void closeButton_Click(System::Object^ sender, System::EventArgs^ e)
        {
            this->Close();
        }
    };
}