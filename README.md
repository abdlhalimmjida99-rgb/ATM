# 🏧 C++ ATM Machine System

![C++](https://img.shields.io/badge/Language-C%2B%2B17-blue.svg)
![IDE](https://img.shields.io/badge/IDE-Visual%20Studio%202022-purple.svg)
![License](https://img.shields.io/badge/License-MIT-green.svg)

A complete console-based **Automated Teller Machine (ATM)** system built in **C++**. This application simulates real-world client-side banking operations, allowing authenticated users to perform secure transactions directly against their account data.

---

## ⚡ Key Features

*   **🔐 Client Authentication:** Secure login system using Account Number and Personal Identification Code (PinCode).
*   **💵 Quick Withdraw:** Preset withdrawal shortcuts for fast operations ($20, $50, $100, etc.).
*   **💳 Normal Withdraw:** Custom withdrawal limits validated against current account balances.
*   **📥 Deposit Funds:** Instant balance top-up with real-time persistence.
*   **📊 Check Balance:** Instant account status and balance lookup.
*   **📁 File Data Persistence:** All transactions dynamically update client records stored in external database/text files.

---

## 🛠️ Architecture & Core Concepts

*   **Object-Oriented Programming (OOP):** Modular design separating UI screens (`clsQuickWithdrawScreen`, `clsDepositScreen`) from core client logic (`clsBankClient`).
*   **Shared Architecture:** Utilizes linked/shared C++ classes across the main Bank Management System and ATM extension to maintain a single source of truth for client data.
*   **File Handling (I/O):** Synchronized text-file parsing and updating to record real-time financial changes.

---

## 📂 Project Structure

```text
├── ATM Project/
│   ├── ATM Project.cpp            # Entry point for the ATM application
│   ├── clsATMMainScreen.h         # Main ATM dashboard menu
│   ├── clsQuickWithdrawScreen.h   # Fast withdrawal options interface
│   ├── clsNormalWithdrawScreen.h  # Custom withdrawal interface
│   ├── clsDepositScreen.h         # Deposit operation logic
│   └── clsCheckBalanceScreen.h    # Balance verification screen
├── Shared/
│   ├── clsBankClient.h            # Core Client entity & data persistence
│   └── clsString.h                # String helper utilities
└── README.md                      # Project documentation
