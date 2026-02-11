#include <Arduino.h>  
#include "process_counter.h"
#include "webserver.h"


// ====================== WebSocket Instance ======================
AsyncWebSocket ws("/ws");
bool SocketIsConnected = false;



const char index_html[] PROGMEM = R"====(
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8">
  <title>ALC Dashboard</title>
  <meta name="viewport" content="width=device-width,initial-scale=1">
  <style>
    * {
      box-sizing: border-box;
      margin: 0;
      padding: 0;
    }
    
    body {
      background: #f4f6fb;
      font-family: 'Segoe UI', Arial, sans-serif;
    }
    
    /* ============ SIDEBAR ============ */
    .sidebar {
      position: fixed;
      left: 0;
      top: 0;
      width: 260px;
      height: 100vh;
      background: linear-gradient(180deg, #2c3e50 0%, #1a252f 100%);
      box-shadow: 3px 0 15px rgba(0,0,0,0.2);
      transition: transform 0.3s cubic-bezier(0.4, 0, 0.2, 1);
      z-index: 1000;
      overflow-y: auto;
      transform: translateX(0); 
    }
    @media (max-width: 768px) {
      body {
        padding-top: 60px; /* Space for hamburger */
      }
      
      .sidebar:not(.active) {
        transform: translateX(-100%) !important;
      }
      
      .main-content {
        margin-left: 0 !important;
      }
      
      header h1 {
        font-size: 1.6em;
        margin-left: 50px; /* Space for hamburger */
      }
    }
    
    .sidebar-header {
      padding: 24px 20px;
      background: rgba(0,0,0,0.2);
      border-bottom: 1px solid rgba(255,255,255,0.1);
    }
    
    .sidebar-logo {
      color: #fff;
      font-size: 1.5em;
      font-weight: bold;
      margin-bottom: 5px;
      letter-spacing: 1px;
    }
    
    .sidebar-version {
      color: #95a5a6;
      font-size: 0.85em;
    }
    
    .sidebar-menu {
      padding: 15px 0;
    }
    
    .menu-item {
      display: flex;
      align-items: center;
      padding: 14px 20px;
      color: #ecf0f1;
      text-decoration: none;
      transition: all 0.2s;
      cursor: pointer;
      border-left: 3px solid transparent;
      position: relative;
    }
    
    .menu-item:hover {
      background: rgba(52, 152, 219, 0.1);
      border-left-color: #3498db;
      padding-left: 25px;
    }
    
    .menu-item.active {
      background: rgba(52, 152, 219, 0.15);
      border-left-color: #3498db;
      color: #3498db;
    }
    
    .menu-icon {
      margin-right: 15px;
      width: 20px;
      height: 20px;
      position: relative;
    }
    
    .menu-divider {
      height: 1px;
      background: rgba(255,255,255,0.1);
      margin: 12px 20px;
    }
    
    .sidebar-footer {
      position: absolute;
      bottom: 0;
      width: 100%;
      padding: 20px;
      background: rgba(0,0,0,0.3);
      color: #95a5a6;
      font-size: 0.8em;
      text-align: center;
      border-top: 1px solid rgba(255,255,255,0.1);
    }
    
    .sidebar-footer a {
      color: #3498db;
      text-decoration: none;
    }
    
    /* ============ CSS ICONS ============ */
    /* Dashboard Icon */
    .icon-dashboard {
      border: 2px solid currentColor;
      border-radius: 3px;
      width: 18px;
      height: 18px;
      position: relative;
    }
    .icon-dashboard::before,
    .icon-dashboard::after {
      content: '';
      position: absolute;
      background: currentColor;
    }
    .icon-dashboard::before {
      width: 6px;
      height: 6px;
      top: 2px;
      left: 2px;
      border-radius: 1px;
    }
    .icon-dashboard::after {
      width: 6px;
      height: 2px;
      bottom: 2px;
      left: 2px;
      border-radius: 1px;
    }
    
    /* Counter Icon */
    .icon-counter {
      width: 18px;
      height: 18px;
      border: 2px solid currentColor;
      border-radius: 2px;
      position: relative;
    }
    .icon-counter::before {
      content: '123';
      position: absolute;
      font-size: 8px;
      font-weight: bold;
      top: 50%;
      left: 50%;
      transform: translate(-50%, -50%);
      color: currentColor;
    }
    
    /* History/Chart Icon */
    .icon-history {
      width: 18px;
      height: 18px;
      position: relative;
    }
    .icon-history::before {
      content: '';
      position: absolute;
      bottom: 0;
      left: 0;
      width: 4px;
      height: 8px;
      background: currentColor;
    }
    .icon-history::after {
      content: '';
      position: absolute;
      bottom: 0;
      left: 7px;
      width: 4px;
      height: 14px;
      background: currentColor;
    }
    .icon-history span {
      position: absolute;
      bottom: 0;
      right: 0;
      width: 4px;
      height: 11px;
      background: currentColor;
    }
    
    /* Network/Wifi Icon */
    .icon-network {
      width: 18px;
      height: 18px;
      position: relative;
    }
    .icon-network::before,
    .icon-network::after {
      content: '';
      position: absolute;
      border: 2px solid currentColor;
      border-radius: 50%;
    }
    .icon-network::before {
      width: 18px;
      height: 18px;
      border-right-color: transparent;
      border-bottom-color: transparent;
      transform: rotate(-45deg);
    }
    .icon-network::after {
      width: 10px;
      height: 10px;
      top: 4px;
      left: 4px;
      border-right-color: transparent;
      border-bottom-color: transparent;
      transform: rotate(-45deg);
    }
    .icon-network span {
      position: absolute;
      width: 3px;
      height: 3px;
      background: currentColor;
      border-radius: 50%;
      bottom: 0;
      right: 0;
    }
    
    /* Settings/Gear Icon */
    .icon-settings {
      width: 18px;
      height: 18px;
      border: 2px solid currentColor;
      border-radius: 50%;
      position: relative;
    }
    .icon-settings::before {
      content: '';
      position: absolute;
      width: 6px;
      height: 6px;
      top: 50%;
      left: 50%;
      transform: translate(-50%, -50%);
      border: 2px solid currentColor;
      border-radius: 50%;
    }
    .icon-settings::after {
      content: '';
      position: absolute;
      width: 2px;
      height: 22px;
      top: -2px;
      left: 8px;
      background: currentColor;
    }
    
    /* Info Icon */
    .icon-info {
      width: 18px;
      height: 18px;
      border: 2px solid currentColor;
      border-radius: 50%;
      position: relative;
    }
    .icon-info::before {
      content: 'i';
      position: absolute;
      font-size: 14px;
      font-weight: bold;
      font-style: italic;
      top: 50%;
      left: 50%;
      transform: translate(-50%, -50%);
      color: currentColor;
    }
    
    /* Restart Icon */
    .icon-restart {
      width: 16px;
      height: 16px;
      border: 2px solid currentColor;
      border-right-color: transparent;
      border-radius: 50%;
      position: relative;
      transform: rotate(-45deg);
    }
    .icon-restart::after {
      content: '';
      position: absolute;
      width: 0;
      height: 0;
      border-left: 5px solid transparent;
      border-right: 5px solid transparent;
      border-bottom: 6px solid currentColor;
      top: -8px;
      right: -3px;
      transform: rotate(45deg);
    }
    
    /* LoRa/Signal Icon */
    .icon-lora {
      width: 18px;
      height: 18px;
      position: relative;
    }
    .icon-lora::before,
    .icon-lora::after {
      content: '';
      position: absolute;
      background: currentColor;
      border-radius: 1px;
    }
    .icon-lora::before {
      width: 2px;
      height: 14px;
      bottom: 0;
      left: 2px;
    }
    .icon-lora::after {
      width: 2px;
      height: 18px;
      bottom: 0;
      left: 7px;
    }
    .icon-lora span {
      position: absolute;
      width: 2px;
      height: 10px;
      background: currentColor;
      bottom: 0;
      right: 3px;
    }
    
    /* ============ HAMBURGER MENU ============ */
    .hamburger {
      display: none;
      position: fixed;
      top: 15px;
      left: 15px;
      z-index: 1001;
      background: #2c3e50;
      border: none;
      border-radius: 8px;
      padding: 12px;
      cursor: pointer;
      box-shadow: 0 3px 10px rgba(0,0,0,0.3);
      transition: all 0.3s;
    }
    
    .hamburger:hover {
      background: #34495e;
      transform: scale(1.05);
    }
    
    .hamburger-box {
      width: 24px;
      height: 18px;
      display: flex;
      flex-direction: column;
      justify-content: space-between;
    }
    
    .hamburger span {
      display: block;
      width: 100%;
      height: 3px;
      background: #fff;
      border-radius: 2px;
      transition: all 0.3s;
    }
    
    .hamburger.active span:nth-child(1) {
      transform: rotate(45deg) translate(6px, 6px);
    }
    .hamburger.active span:nth-child(2) {
      opacity: 0;
    }
    .hamburger.active span:nth-child(3) {
      transform: rotate(-45deg) translate(6px, -6px);
    }
    
    @media (max-width: 768px) {
      .hamburger {
        display: block;
      }
    }
    
    /* ============ OVERLAY ============ */
    .sidebar-overlay {
      display: none;
      position: fixed;
      top: 0;
      left: 0;
      width: 100vw;
      height: 100vh;
      background: rgba(0,0,0,0.6);
      z-index: 999;
      opacity: 0;
      transition: opacity 0.3s;
    }
    
    .sidebar-overlay.active {
      display: block;
      opacity: 1;
    }
    
    /* ============ MAIN CONTENT ============ */
    .main-content {
      margin-left: 260px;
      transition: margin-left 0.3s;
      min-height: 100vh;
      padding-bottom: 50px;
    }

    @media (max-width: 768px) {
      .main-content {
        margin-left: 0;
      }
    }
    
    header {
      background: #fff;
      box-shadow: 0 2px 8px rgba(0,0,0,0.04);
      padding: 20px;
      margin-bottom: 30px;
    }
    
    header h1 {
      text-align: center;
      color: #2c3e50;
      font-size: 2.2em;
      margin: 0;
    }
    
    @media (max-width: 768px) {
      .sidebar:not(.active) {
        transform: translateX(-100%) !important;
      }
      .main-content {
        margin-left: 0 !important;
      }
    }
    
    .dashboard {
      max-width: 1100px;
      margin: 40px auto;
      display: flex;
      flex-wrap: wrap;
      gap: 28px;
      justify-content: center;
      padding: 0 15px;
    }
    
    .card {
      background: #fff;
      border-radius: 14px;
      box-shadow: 0 2px 12px rgba(0,0,0,0.08);
      padding: 28px 24px 20px 24px;
      width: 240px;
      position: relative;
      display: flex;
      flex-direction: column;
      align-items: stretch;
    }
    
    .card-header {
      display: flex;
      justify-content: space-between;
      align-items: center;
      margin-bottom: 18px;
    }
    
    .card-id {
      font-weight: bold;
      color: #0078d7;
      font-size: 1.1em;
    }
    
    .card-name {
      font-size: 1.1em;
      color: #2c3e50;
      margin-left: 8px;
      flex: 1;
    }
    
    .setting-btn {
      background: #eaf6ff;
      border: none;
      border-radius: 5px;
      color: #0078d7;
      font-size: 1.1em;
      padding: 4px 10px;
      cursor: pointer;
      transition: background 0.2s;
    }
    
    .setting-btn:hover {
      background: #cbe6ff;
    }
    
    .input-row {
      display: flex;
      justify-content: space-between;
      align-items: center;
      margin-bottom: 12px;
    }
    
    .input-row label {
      color: #34495e;
      font-weight: 500;
      width: 60px;
    }
    
    .input-row input {
      width: 110px;
      padding: 6px 8px;
      border: 1px solid #d0d7de;
      border-radius: 5px;
      font-size: 1em;
      background: #f8fafc;
      text-align: right;
    }
    
    .reset-btn {
      margin-top: 10px;
      background: #ff4d4f;
      color: #fff;
      border: none;
      border-radius: 6px;
      font-size: 1em;
      font-weight: 600;
      padding: 7px 0;
      cursor: pointer;
      transition: background 0.2s;
    }
    
    .reset-btn:hover {
      background: #d9363e;
    }
    
    /* Modal styles */
    .modal {
      display: none;
      position: fixed;
      z-index: 2000;
      left: 0;
      top: 0;
      width: 100vw;
      height: 100vh;
      background: rgba(0,0,0,0.4);
      justify-content: center;
      align-items: center;
    }
    
    .modal-content {
      background: #fff;
      border-radius: 10px;
      padding: 28px 32px 18px 32px;
      min-width: 320px;
      max-width: 90%;
      box-shadow: 0 2px 16px rgba(0,0,0,0.15);
      position: relative;
      max-height: 90vh;
      overflow-y: auto;
    }
    
    .modal-header {
      font-size: 1.2em;
      font-weight: bold;
      color: #0078d7;
      margin-bottom: 16px;
    }
    
    .modal-row {
      margin-bottom: 14px;
      display: flex;
      align-items: center;
      gap: 10px;
    }
    
    .modal-row label {
      width: 90px;
      color: #34495e;
      font-weight: 500;
    }
    
    .modal-row input {
      flex: 1;
      padding: 6px 8px;
      border: 1px solid #d0d7de;
      border-radius: 5px;
      font-size: 1em;
      background: #f8fafc;
    }
    
    .modal-actions {
      display: flex;
      justify-content: flex-end;
      gap: 10px;
      margin-top: 10px;
    }
    
    .modal-btn {
      background: #0078d7;
      color: #fff;
      border: none;
      border-radius: 6px;
      font-size: 1em;
      font-weight: 600;
      padding: 7px 18px;
      cursor: pointer;
      transition: background 0.2s;
    }
    
    .modal-btn.cancel {
      background: #aaa;
    }
    
    .modal-btn:hover:not(.cancel) {
      background: #005fa3;
    }
    
    .modal-btn.cancel:hover {
      background: #888;
    }
    
    .modal-error {
      color: #d9363e;
      font-size: 0.98em;
      margin-bottom: 8px;
      min-height: 18px;
    }
    
    footer {
      text-align: center;
      margin-top: 40px;
      color: #888;
      font-size: 1em;
      padding-bottom: 24px;
    }


    
    /* Password Toggle Button Hover */
    #toggle-password:hover svg {
      stroke: #2196F3;
    }

    #toggle-password:active {
      transform: translateY(-50%) scale(0.95);
    }
    /* Play Button - Xanh lá (Start/Go) */
    .play-button {
      width: 150px;
      height: 50px;
      cursor: pointer;
      display: flex;
      align-items: center;
      background: #28a745;
      border: none;
      border-radius: 5px;
      box-shadow: 0 2px 8px rgba(40, 167, 69, 0.3);
    }

    .play-button,
    .play-button span {
      transition: 200ms;
    }

    .play-button .text {
      transform: translateX(35px);
      color: white;
      font-weight: bold;
    }

    .play-button .icon {
      position: absolute;
      border-left: 1px solid #218838;
      transform: translateX(110px);
      height: 40px;
      width: 40px;
      display: flex;
      align-items: center;
      justify-content: center;
    }

    .play-button .play-triangle {
      width: 0;
      height: 0;
      border-style: solid;
      border-width: 10px 0 10px 16px;
      border-color: transparent transparent transparent #eee;
      margin-left: 3px;
      transition: transform 100ms;
    }
    .play-button.running {
      background: #ffc107 !important;  /* Màu vàng warning */
    }

    .play-button.running:hover {
      background: #ffb300 !important;
    }

    .play-button.running .text {
      color: white;
    }


    .play-button:hover {
      background: #218838;
    }

    .play-button:hover .text {
      color: transparent;
    }

    .play-button:hover .icon {
      width: 150px;
      border-left: none;
      transform: translateX(0);
    }

    .play-button:focus {
      outline: none;
    }

    .play-button:active .play-triangle {
      transform: scale(0.8);
    }

    /* Clear Button - Xám (Reset/Neutral) */
    .clear-button {
      width: 150px;
      height: 50px;
      cursor: pointer;
      display: flex;
      align-items: center;
      background: #6c757d;
      border: none;
      border-radius: 5px;
      box-shadow: 0 2px 8px rgba(108, 117, 125, 0.3);
    }

    .clear-button,
    .clear-button span {
      transition: 200ms;
    }

    .clear-button .text {
      transform: translateX(35px);
      color: white;
      font-weight: bold;
    }

    .clear-button .icon {
      position: absolute;
      border-left: 1px solid #545b62;
      transform: translateX(110px);
      height: 40px;
      width: 40px;
      display: flex;
      align-items: center;
      justify-content: center;
    }

    .trash-icon {
      position: relative;
      width: 18px;
      height: 20px;
      display: flex;
      flex-direction: column;
      align-items: center;
      transition: transform 100ms;
    }

    .trash-lid {
      width: 20px;
      height: 3px;
      background: #eee;
      border-radius: 2px;
      position: relative;
      margin-bottom: 2px;
    }

    .trash-lid::before {
      content: '';
      position: absolute;
      top: -4px;
      left: 50%;
      transform: translateX(-50%);
      width: 10px;
      height: 3px;
      background: #eee;
      border-radius: 2px 2px 0 0;
    }

    .trash-body {
      width: 16px;
      height: 14px;
      background: #eee;
      border-radius: 0 0 2px 2px;
      position: relative;
    }

    .trash-body::before,
    .trash-body::after {
      content: '';
      position: absolute;
      width: 2px;
      height: 8px;
      background: #6c757d;
      top: 3px;
      border-radius: 1px;
    }

    .trash-body::before {
      left: 4px;
    }

    .trash-body::after {
      right: 4px;
    }

    .clear-button:hover {
      background: #5a6268;
    }

    .clear-button:hover .text {
      color: transparent;
    }

    .clear-button:hover .icon {
      width: 150px;
      border-left: none;
      transform: translateX(0);
    }

    .clear-button:focus {
      outline: none;
    }

    .clear-button:active .trash-icon {
      transform: scale(0.8);
    }

    /* Power Button - Đỏ (Danger/Stop) */
    .power-button {
      width: 150px;
      height: 50px;
      cursor: pointer;
      display: flex;
      align-items: center;
      background: #dc3545;
      border: none;
      border-radius: 5px;
      box-shadow: 0 2px 8px rgba(220, 53, 69, 0.3);
    }

    .power-button,
    .power-button span {
      transition: 200ms;
    }

    .power-button .text {
      transform: translateX(35px);
      color: white;
      font-weight: bold;
    }
    .power-button.off {
        background: #e74c3c;
        border-color: #c0392b;
    }

    .power-button.off:hover {
        background: #c0392b;
    }

    .power-button.on {
        background: #FF9800 ;
        border-color: #f3bc6a;
    }

    .power-button.on:hover {
        background: #f3bc6a;
    } 

    .power-button .icon {
      position: absolute;
      border-left: 1px solid #bd2130;
      transform: translateX(110px);
      height: 40px;
      width: 40px;
      display: flex;
      align-items: center;
      justify-content: center;
    }

    .power-icon {
      position: relative;
      width: 20px;
      height: 20px;
      display: flex;
      align-items: center;
      justify-content: center;
      transition: transform 100ms;
    }

    .power-circle {
      width: 18px;
      height: 18px;
      border: 2.5px solid #eee;
      border-radius: 50%;
      border-top-color: transparent;
      position: absolute;
    }

    .power-line {
      width: 2.5px;
      height: 10px;
      background: #eee;
      border-radius: 2px;
      position: absolute;
      top: -1px;
    }

    .power-button:hover {
      background: #c82333;
    }

    .power-button:hover .text {
      color: transparent;
    }

    .power-button:hover .icon {
      width: 150px;
      border-left: none;
      transform: translateX(0);
    }

    .power-button:focus {
      outline: none;
    }

    .power-button:active .power-icon {
      transform: scale(0.8) rotate(180deg);
    }

    /* Blue Circle Icon */
    .blue-circle-icon {
    width: 14px;
    height: 14px;
    background: #4a90e2;
    border-radius: 50%;
    display: inline-block;
    box-shadow: 0 0 4px rgba(74, 144, 226, 0.5);
    }

    /* Table Styles */
    .table-row {
    display: grid;
    grid-template-columns: 140px 1fr;
    border-bottom: 1px solid #dee2e6;
    transition: background 0.2s;
    }

    .table-row:last-child {
    border-bottom: none;
    }

    .table-row:hover {
    background: #f8f9fa;
    }

    .table-cell-label {
    padding: 12px 15px;
    color: #495057;
    font-weight: 500;
    border-right: 1px solid #dee2e6;
    display: flex;
    align-items: center;
    }

    .table-cell-value {
    padding: 8px 15px;
    display: flex;
    gap: 8px;
    align-items: center;
    }

    /* Refresh Button */
    .refresh-btn {
    width: 32px;
    height: 32px;
    border: 2px solid #6c757d;
    border-radius: 50%;
    background: #fff;
    cursor: pointer;
    display: flex;
    align-items: center;
    justify-content: center;
    transition: all 0.3s;
    flex-shrink: 0;
    }

    .refresh-btn:hover {
    background: #6c757d;
    transform: rotate(180deg);
    }

    .refresh-btn:hover .refresh-icon {
    color: #fff;
    }

    .refresh-icon {
    font-size: 18px;
    font-weight: bold;
    color: #6c757d;
    transition: color 0.2s;
    }

    /* Value Input */
    .value-input {
      flex: 1 1 auto;
      max-width: 180px; 
      padding: 8px 12px;
      border: 1px solid #ced4da;
      border-radius: 4px;
      font-size: 0.95em;
      outline: none;
      transition: border-color 0.2s;
      min-width: 0;
    }

    .value-input:focus {
    border-color: #4a90e2;
    box-shadow: 0 0 0 2px rgba(74, 144, 226, 0.1);
    }
    @media (max-width: 768px) {
      .value-input {
        max-width: 110px !important;
        font-size: 0.9em !important;
        padding: 6px 8px !important;
      }
      
      .set-btn {
        font-size: 0.85em !important;
        padding: 6px 12px !important;
      }
      
      .refresh-btn {
        width: 28px !important;
        height: 28px !important;
      }
    }

    /* Set Button */
    .set-btn {
    padding: 8px 20px;
    background: #28a745;
    color: #fff;
    border: none;
    border-radius: 4px;
    font-weight: 600;
    cursor: pointer;
    transition: all 0.2s;
    white-space: nowrap;
    flex-shrink: 0;
    }

    .set-btn:hover {
    background: #218838;
    transform: translateY(-1px);
    box-shadow: 0 2px 4px rgba(0, 0, 0, 0.2);
    }

    .set-btn:active {
    transform: translateY(0);
    }

    /* Mobile Button*/
    @media (max-width: 768px) {
      .play-button,
      .clear-button,
      .power-button {
        width: 120px;
        height: 45px;
      }
      
      .play-button .text,
      .clear-button .text,
      .power-button .text {
        transform: translateX(28px);
        font-size: 0.95em;
      }
      
      .play-button .icon,
      .clear-button .icon,
      .power-button .icon {
        transform: translateX(80px);
        height:35px;
        width: 35px;
      }
      
      /* Hover animation - SAME as desktop */
      .play-button:hover .icon,
      .clear-button:hover .icon,
      .power-button:hover .icon {
        width: 120px !important;
        border-left: none !important;
        transform: translateX(0) !important;
      }
      
      .play-button:hover .text,
      .clear-button:hover .text,
      .power-button:hover .text {
        color: transparent !important;
      }
    }

    .revert-btn {
    background: #6c757d; /* xám trung tính */
    color: white;
    border: none;
    border-radius: 6px;
    padding: 8px 10px;
    margin-right: 8px;
    cursor: pointer;
    font-size: 1.1em;
   }
    /* Tab Buttons */
    .tab-btn {
      flex: 1;
      padding: 12px 20px;
      background: #e9ecef;
      color: #495057;
      border: none;
      border-radius: 6px;
      font-size: 1em;
      font-weight: 600;
      cursor: pointer;
      transition: all 0.2s;
    }

    .tab-btn:hover {
      background: #d3d9df;
    }

    .tab-btn.active {
      background: #0078d7;
      color: white;
      box-shadow: 0 2px 6px rgba(0,120,215,0.3);
    }
  </style>
</head>
<body>
  
  <!-- ============ HAMBURGER MENU ============ -->
  <button class="hamburger" id="hamburger">
    <div class="hamburger-box">
      <span></span>
      <span></span>
      <span></span>
    </div>
  </button>
  <!-- ============ OVERLAY ============ -->
  <div class="sidebar-overlay" id="sidebarOverlay"></div>
  
  <!-- ============ SIDEBAR ============ -->
  <div class="sidebar" id="sidebar">
    <div class="sidebar-header">
      <div class="sidebar-logo">ALC System</div>
      <div class="sidebar-version">QuickGain v2.0</div>
    </div>
    
    <div class="sidebar-menu">
      <a href="#" class="menu-item active" onclick="showPage('dashboard', event)">
        <div class="menu-icon">
          <div class="icon-dashboard"></div>
        </div>
        <span>Dashboard</span>
      </a>
      
      <a href="#" class="menu-item" onclick="showPage('counters', event)">
        <div class="menu-icon">
          <div class="icon-counter"></div>
        </div>
        <span>Counters</span>
      </a>
      
      <a href="#" class="menu-item" onclick="showPage('history', event)">
        <div class="menu-icon">
          <div class="icon-history"><span></span></div>
        </div>
        <span>History</span>
      </a>
      
      <div class="menu-divider"></div>
      
      <a href="/loraaddr" class="menu-item">
        <div class="menu-icon">
          <div class="icon-lora"><span></span></div>
        </div>
        <span>LoRa Config</span>
      </a>
      
      <a href="#" class="menu-item" onclick="showPage('network', event)">
        <div class="menu-icon">
          <div class="icon-network"><span></span></div>
        </div>
        <span>Network</span>
      </a>
      
      <a href="#" class="menu-item" onclick="showPage('settings', event)">
        <div class="menu-icon">
          <div class="icon-settings"></div>
        </div>
        <span>Settings</span>
      </a>
      
      <div class="menu-divider"></div>
      
      <a href="#" class="menu-item" onclick="showPage('about', event)">
        <div class="menu-icon">
          <div class="icon-info"></div>
        </div>
        <span>About</span>
      </a>
      
      <a href="#" class="menu-item" onclick="restartESP(event)">
        <div class="menu-icon">
          <div class="icon-restart"></div>
        </div>
        <span>Restart ESP</span>
      </a>
    </div>
    
    <div class="sidebar-footer">
      © 2025 i-Soft<br>
      <a href="https://i-soft.com.vn" target="_blank">i-soft.com.vn</a>
    </div>
  </div>
  
  <!-- ============ MAIN CONTENT ============ -->
  <div class="main-content">
    <!-- Header -->
    <header>
      <h1>ALC QuickGain</h1>
    </header>

    <!-- Total Card -->
    <div class="card" id="total-card" style="width:90%;max-width:520px;text-align:center;font-size:2.2em;background:#4a90e2;margin-bottom:18px;display:block;margin-left:auto;margin-right:auto;position:relative;border:3px solid #357abd;box-shadow:0 4px 15px rgba(74,144,226,0.3);">
      
      <div style="font-size:1.2em;color:#ffffff;font-weight:bold;margin-bottom:15px;text-transform:uppercase;letter-spacing:2px;border-bottom:2px solid rgba(255,255,255,0.2);padding-bottom:8px;">Overview</div>
      
      <div style="display:flex;justify-content:space-around;">
        <div>
          <div style="color:#e3f2fd;font-size:0.7em;text-transform:uppercase;letter-spacing:1px;">Total Plan</div>
          <div id="total-plan" style="font-size:2.5em;font-weight:bold;color:#00ff88;cursor:pointer;text-shadow:0 0 10px rgba(0,255,136,0.5);" onclick="openTotalPlanModal()">0</div>
        </div>
      </div>
      
      <div style="margin-top:15px;">
        <div style="color:#e3f2fd;font-size:0.7em;text-transform:uppercase;letter-spacing:1px;">Total Result</div>
        <div id="total-result" style="font-size:2.5em;font-weight:bold;color:#ff4444;text-shadow:0 0 10px rgba(255,68,68,0.5);">0</div>
      </div>
      
      <!-- OT góc phải dưới  -->
      <div style="position:absolute;bottom:10px;right:15px;text-align:right;">
        <div style="color:#e3f2fd;font-size:0.45em;margin-bottom:2px;text-transform:uppercase;letter-spacing:1px;">Overtime</div>
        <div id="total-ot" style="font-size:1.25em;font-weight:600;color:#ff9800;font-family:monospace;text-shadow:0 0 8px rgba(255,152,0,0.5);">
          <span id="ot-hours">00</span>:<span id="ot-minutes">00</span>
        </div>
      </div>
    </div>

    <!-- Password & Control Panel -->
    <div style="max-width:520px;margin:20px auto;padding:15px;">
        
        <!-- Status Message -->
        <div id="status-message" style="text-align:center;margin-bottom:12px;min-height:20px;color:#d9363e;font-size:0.9em;">
        <!-- Status will be displayed here -->
        </div>
        
        <!-- System Name -->
        <div style="text-align:center;margin-bottom:15px;">
        <h2 style="color:#2c3e50;font-size:1.5em;margin:0;">Lookline</h2>
        </div>
        
        <div style="display:flex;gap:8px;margin-bottom:15px;">
          <!-- Password Container với Eye Icon -->
          <div style="flex:1;position:relative;">
            <input 
                type="password" 
                id="password-input" 
                placeholder="Password"
                style="width:100%;padding:10px 40px 10px 12px;border:1px solid #ccc;border-radius:6px;font-size:1em;outline:none;box-sizing:border-box;"
            >
            <button 
                type="button"
                id="toggle-password"
                onclick="togglePasswordVisibility()"
                style="position:absolute;right:10px;top:50%;transform:translateY(-50%);background:none;border:none;cursor:pointer;padding:5px;display:flex;align-items:center;justify-content:center;"
                title="Show/Hide Password"
            >
              <svg id="eye-icon" width="20" height="20" viewBox="0 0 24 24" fill="none" stroke="#666" stroke-width="2" stroke-linecap="round" stroke-linejoin="round">
                <path d="M1 12s4-8 11-8 11 8 11 8-4 8-11 8-11-8-11-8z"></path>
                <circle cx="12" cy="12" r="3"></circle>
              </svg>
              <svg id="eye-off-icon" width="20" height="20" viewBox="0 0 24 24" fill="none" stroke="#666" stroke-width="2" stroke-linecap="round" stroke-linejoin="round" style="display:none;">
                <path d="M17.94 17.94A10.07 10.07 0 0 1 12 20c-7 0-11-8-11-8a18.45 18.45 0 0 1 5.06-5.94M9.9 4.24A9.12 9.12 0 0 1 12 4c7 0 11 8 11 8a18.5 18.5 0 0 1-2.16 3.19m-6.72-1.07a3 3 0 1 1-4.24-4.24"></path>
                <line x1="1" y1="1" x2="23" y2="23"></line>
              </svg>
            </button>
          </div>
          
          <!-- Nút Settings Password với SVG Icon -->
          <button 
              onclick="openChangePasswordModal()"
              style="padding:10px 16px;background:#6c757d;color:#fff;border:none;border-radius:6px;cursor:pointer;display:flex;align-items:center;justify-content:center;"
              title="Change Password"
          >
            <svg width="20" height="20" viewBox="0 0 24 24" fill="none" stroke="#fff" stroke-width="2" stroke-linecap="round" stroke-linejoin="round">
              <circle cx="12" cy="12" r="3"></circle>
              <path d="M12 1v6M12 17v6M4.22 4.22l4.24 4.24M15.54 15.54l4.24 4.24M1 12h6M17 12h6M4.22 19.78l4.24-4.24M15.54 8.46l4.24-4.24"></path>
            </svg>
          </button>
          
          <!-- Nút Send -->
          <button 
              onclick="submitPassword()"
              style="padding:10px 24px;background:#2196F3;color:#fff;border:none;border-radius:6px;font-size:1em;font-weight:600;cursor:pointer;"
          >
              Send
          </button>
        </div>
        
        <!-- Control Buttons -->
        <div style="display:flex;justify-content:center;gap:12px;margin-bottom:20px;flex-wrap:wrap;padding:0 10px;">
        <!-- Play Button -->
        <button class="play-button" id="playButton" onclick="handlePlay()" data-running="false">
            <span class="text" id="playButtonText">Play</span>
            <span class="icon">
                <span class="play-triangle" id="playIcon"></span>
            </span>
        </button>
        
        <!-- Clear Button -->
        <button class="clear-button" onclick="handleClear()">
            <span class="text">Clear</span>
            <span class="icon">
            <span class="trash-icon">
                <span class="trash-lid"></span>
                <span class="trash-body"></span>
            </span>
            </span>
        </button>
        
        <!-- Power Button -->
        <button class="power-button" onclick="handlePower()">
            <span class="text">Power</span>
            <span class="icon">
            <span class="power-icon">
                <span class="power-circle"></span>
                <span class="power-line"></span>
            </span>
            </span>
        </button>
        </div>

        <!-- Lookline Checkbox -->
        <div style="background:#f8f9fa;padding:15px;border-radius:8px;margin-bottom:20px;border:2px solid #dee2e6;">
        <label style="display:flex;align-items:center;cursor:pointer;user-select:none;">
            <span class="blue-circle-icon"></span>
            <span style="font-size:1.1em;font-weight:600;color:#2c3e50;margin-left:8px;">
            Lookline
            </span>
            <input 
            type="checkbox" 
            id="lookline-checkbox" 
            onchange="toggleLookline(this)"
            style="width:20px;height:20px;margin-left:auto;cursor:pointer;accent-color:#4a90e2;"
            >
        </label>
        </div>

        <!-- Tab Buttons -->
        <div style="display:flex;gap:10px;margin-bottom:15px;">
          <button id="settings-tab-btn" class="tab-btn active" onclick="switchTab('settings')">
            Settings
          </button>
          <button id="device-config-tab-btn" class="tab-btn" style="display:none;" onclick="switchTab('device-config')">
            Device Config
          </button>
        </div>

        <!-- Settings Table -->
        <div id="settings-table" style="background:#fff;border-radius:8px;overflow:hidden;box-shadow:0 2px 8px rgba(0,0,0,0.1);overflow-x:auto;">
        
        <!-- Table Header -->
        <div class="table-header-row" style="display:grid;grid-template-columns:clamp(80px,25vw,140px) 1fr;background:#e9ecef;border-bottom:2px solid #dee2e6;">
            <div style="padding:12px 15px;font-weight:bold;color:#495057;border-right:1px solid #dee2e6;">Label</div>
            <div style="padding:12px 15px;font-weight:bold;color:#495057;">Value</div>
        </div>

          <!-- Plan Row -->
          <div class="table-row">
              <div class="table-cell-label">Plan</div>
              <div class="table-cell-value">
                  <button class="refresh-btn" onclick="undoLastPlan()" title="Undo lần thay đổi cuối (quay về giá trị trước)">
                      <span class="refresh-icon">↻</span>
                  </button>
                  
                  <input type="number" 
                        id="plan-input" 
                        class="value-input"
                        min="0" 
                        max="9999"
                        onblur="autoSavePlan('plan-input')" 
                        onchange="autoSavePlan('plan-input')">
                  
                  <button class="set-btn" onclick="autoSavePlan('plan-input')">Set</button>
              </div>
          </div>

        <!-- Plan set Row -->
        <div class="table-row">
            <div class="table-cell-label">Plan set</div>
            <div class="table-cell-value">
                <button class="refresh-btn" onclick="undoLastPlanSet()" title="Undo lần thay đổi cuối">
                    <span class="refresh-icon">↻</span>
                </button>
                <input type="number" 
                      id="plan-set-input" 
                      class="value-input"
                      min="0" 
                      max="255"
                      onblur="autoSavePlanSet('plan-set-input')" 
                      onchange="autoSavePlanSet('plan-set-input')">
                <button class="set-btn" onclick="autoSavePlanSet('plan-set-input')">Set</button>
            </div>
        </div>

        <!-- Result Row -->
        <div class="table-row">
            <div class="table-cell-label">Result</div>
            <div class="table-cell-value">
                <button class="refresh-btn" onclick="undoLastResult()" title="Undo lần thay đổi cuối">
                    <span class="refresh-icon">↻</span>
                </button>
                <input type="number" 
                      id="result-input" 
                      class="value-input"
                      min="0" 
                      max="9999"
                      onblur="autoSaveResult('result-input')" 
                      onchange="autoSaveResult('result-input')">
                <button class="set-btn" onclick="autoSaveResult('result-input')">Set</button>
            </div>
        </div>


        <!-- Result set Row -->
        <div class="table-row">
            <div class="table-cell-label">Result set</div>
            <div class="table-cell-value">
                <button class="refresh-btn" onclick="undoLastResultSet()" title="Undo lần thay đổi cuối">
                    <span class="refresh-icon">↻</span>
                </button>
                <input type="number" 
                      id="result-set-input" 
                      class="value-input"
                      min="0" 
                      max="255"
                      onblur="autoSaveResultSet('result-set-input')" 
                      onchange="autoSaveResultSet('result-set-input')">
                <button class="set-btn" onclick="autoSaveResultSet('result-set-input')">Set</button>
            </div>
        </div>

          <!-- Plan max value Row -->
          <div class="table-row">
              <div class="table-cell-label">Plan max value</div>
              <div class="table-cell-value">
                  <button class="refresh-btn" onclick="undoLastPlanMax()" title="Undo lần thay đổi cuối">
                      <span class="refresh-icon">↻</span>
                  </button>
                  <input type="number"
                        id="plan-max-input"
                        class="value-input"
                        min="1000"
                        max="9999"
                        onblur="autoSavePlanMax('plan-max-input')"
                        onchange="autoSavePlanMax('plan-max-input')"
                        onkeyup="if(event.key==='Enter') autoSavePlanMax('plan-max-input')">
                  <button class="set-btn" onclick="autoSavePlanMax()">Set</button>
              </div>
          </div>
        <!-- PCS/h Row -->
        <div class="table-row">
            <div class="table-cell-label">PCS/h</div>
            <div class="table-cell-value">
            <button class="refresh-btn" onclick="refreshValue('pcs-h')" title="Refresh">
                <span class="refresh-icon">↻</span>
            </button>
            <input type="number" id="pcs-h-input" value="400" class="value-input">
            <button class="set-btn" onclick="setValue('pcs-h')">Set</button>
            </div>
        </div>
        <!-- Time increase Row -->
        <div class="table-row">
            <div class="table-cell-label">Time increase (s)</div>
            <div class="table-cell-value">
            <button class="refresh-btn" onclick="refreshValue('time-increase')" title="Refresh">
                <span class="refresh-icon">↻</span>
            </button>
            <input type="number" 
                  id="time-increase-input" 
                  class="value-input"
                  min="50"
                  max="10000"
                  step="10"
                  onblur="autoSaveTimeIncrease('time-increase-input')"
                  onchange="autoSaveTimeIncrease('time-increase-input')">
            <button class="set-btn" onclick="autoSaveTimeIncrease('time-increase-input')">Set</button>
            </div>
        </div>
    </div>

    <!-- Device Config Table (Hidden by default) -->
    <div id="device-config-table" style="background:#fff;border-radius:8px;overflow:hidden;box-shadow:0 2px 8px rgba(0,0,0,0.1);display:none;">
      
      <!-- Table Header -->
      <div class="table-header-row" style="display:grid;grid-template-columns:clamp(80px,25vw,140px) 1fr;background:#e9ecef;border-bottom:2px solid #dee2e6;">
        <div style="padding:12px 15px;font-weight:bold;color:#495057;border-right:1px solid #dee2e6;">Label</div>
        <div style="padding:12px 15px;font-weight:bold;color:#495057;">Value</div>
      </div>

      <!-- Line Name Row -->
      <div class="table-row">
        <div class="table-cell-label">Line Name</div>
        <div class="table-cell-value">
          <input type="text" 
                id="line-name-input" 
                class="value-input"
                maxlength="31"
                placeholder="Line1"
                onblur="autoSaveDeviceConfig()">
          <button class="set-btn" onclick="autoSaveDeviceConfig()">Set</button>
        </div>
      </div>

      <!-- Device ID Row -->
      <div class="table-row">
        <div class="table-cell-label">Device ID</div>
        <div class="table-cell-value">
          <input type="number" 
                id="device-id-input" 
                class="value-input"
                min="1"
                max="255"
                onblur="autoSaveDeviceConfig()">
          <button class="set-btn" onclick="autoSaveDeviceConfig()">Set</button>
        </div>
      </div>
    </div>

<div style="text-align:center;margin-bottom:18px;display:none;">
  <button class="reset-btn" style="padding:10px;" id="resetBtn">Đặt lại tất cả tổng sản lượng!</button>
</div>
    </div>
    <!-- Modal xác nhận reset -->
    <div class="modal" id="resetModal">
      <div class="modal-content">
        <h3>Bạn có chắc muốn đặt lại tất cả tổng sản lượng?</h3>
        <button class="btn modal-btn" id="confirmReset">Đồng ý</button>
        <button class="modal-btn cancel" id="cancelReset" style="background-color:#888;">Hủy</button>
      </div>
    </div>
    
    <div class="dashboard" id="dashboard" style="display:none;">
      <!-- Cards will be rendered here -->
    </div>

    <!-- Footer -->
    <footer>
      <div style="margin-bottom:18px;display:none;">
        <button class="btn modal-btn" onclick="window.open('/loraaddr', '_blank')">Cấu hình địa chỉ</button>
      </div>
      <h3>2025 i-Soft All rights reserved</h3>
      <i>i-soft.com.vn</i>
    </footer>
  </div>

  <!-- Modal chỉnh sửa Total Plan -->
  <div class="modal" id="totalPlanModal">
    <div class="modal-content" style="min-width:280px;">
      <div class="modal-header">Chỉnh Sửa Kế Hoạch Tổng</div>
      <div class="modal-error" id="totalPlanModalError"></div>
      <form id="totalPlanForm" autocomplete="off">
        <div class="modal-row">
          <label>Kế hoạch hiện tại:</label>
          <input type="number" id="currentPlanDisplay" min="0" disabled style="background:#eee;">
        </div>
        <div class="modal-row">
          <label>Giá trị mới:</label>
          <input type="number" id="totalPlanInput" min="0" required onblur="autoSavePlan()" onchange="autoSavePlan()">
        </div>
        <div class="modal-row" style="flex-direction:column; align-items:flex-start; margin-bottom:20px;">
          <label style="margin-bottom:6px; font-weight:500;">Tốc độ tự động (giây):</label>
          <div style="display:flex; align-items:center; width:100%; gap:10px;">
            <button type="button" id="speedDecreaseBtn" style="padding:10px 18px; font-size:1.4em; background:#ccc; border:none; border-radius:6px; cursor:pointer;">–</button>
            <input type="number" id="planSpeedInput" min="0.5" max="10" step="0.1" style="flex:1; padding:12px; font-size:1.4em; text-align:center; border:1px solid #d0d7de; border-radius:6px;" onblur="autoSaveSpeed()" onchange="autoSaveSpeed()">
            <button type="button" id="speedIncreaseBtn" style="padding:10px 18px; font-size:1.4em; background:#ccc; border:none; border-radius:6px; cursor:pointer;">+</button>
          </div>
          <small style="margin-top:6px; color:#555; align-self:center;">(0.5 → 10 giây, ví dụ: 2.3)</small>
        </div>
        <div class="modal-row" style="justify-content:flex-start; gap:20px; margin-top:20px;">
          <label style="width:auto; font-weight:bold;">Auto Increment:</label>
          <button type="button" id="autoStartBtn" class="modal-btn" style="background:#28a745; padding:8px 16px;">START</button>
          <button type="button" id="autoStopBtn" class="modal-btn cancel" style="padding:8px 16px; display:none;">STOP</button>
        </div>
        <div class="modal-actions">
          <button type="button" class="modal-btn cancel" onclick="closeTotalPlanModal()">Đóng</button>
          <button type="submit" class="modal-btn">Lưu Kế Hoạch</button>
        </div>
      </form>
    </div>
  </div>
  <!-- Modal Change Password -->
  <div class="modal" id="changePasswordModal">
    <div class="modal-content" style="min-width:280px;">
      <div class="modal-header">Đổi Mật Khẩu</div>
      <div class="modal-error" id="changePasswordError"></div>
      <form id="changePasswordForm" autocomplete="off">
        <div class="modal-row">
          <label>Mật khẩu cũ:</label>
          <input type="password" id="oldPasswordInput" required>
        </div>
        <div class="modal-row">
          <label>Mật khẩu mới:</label>
          <input type="password" id="newPasswordInput" required>
        </div>
        <div class="modal-row">
          <label>Nhập lại:</label>
          <input type="password" id="confirmPasswordInput" required>
        </div>
        <div class="modal-actions">
          <button type="button" class="modal-btn cancel" onclick="closeChangePasswordModal()">Hủy</button>
          <button type="submit" class="modal-btn">Đổi Mật Khẩu</button>
        </div>
      </form>
    </div>
  </div>


  <!-- Modal cài đặt Counter -->
  <div class="modal" id="settingModal">
    <div class="modal-content">
      <div class="modal-header" id="modalTitle">Cài Đặt Sản Lượng</div>
      <div class="modal-error" id="modalError"></div>
      <form id="modalForm" autocomplete="off">
        <div id="modalSettingFields" style="display:block;">
          <div class="modal-row">
            <label>Tên :</label>
            <input type="text" id="modalName" name="modalName" required>
          </div>
          <div class="modal-row">
            <label>Bội số:</label>
            <input type="number" id="modalInc" min="1" max="1000" required>
          </div>
          <div class="modal-row">
            <label>Độ Trễ:</label>
            <input type="number" id="modalFilter" min="0" max="10000" required>
          </div>
        </div>
        <div class="modal-actions">
          <button type="button" class="modal-btn cancel" onclick="closeModal()">Hủy</button>
          <button type="submit" class="modal-btn" id="modalSubmitBtn">OK</button>
        </div>
      </form>
    </div>
  </div>

  <script>
    //==========CONFIG CHO TẤT CẢ FIELDS ==========//
    let displayEnabled = true;
    let isLoggedIn = false; 
    const FIELD_CONFIG = {
        plan: {
            api: '/api/setplan',
            param: 'plan',
            min: 0,
            max: 9999,
            inputIds: ['plan-input', 'totalPlanInput'],
            displayIds: ['total-plan', 'currentPlanDisplay']
        },
        planSet: {
            api: '/api/plan-set',
            param: 'value',
            min: 0,
            max: 255,
            inputIds: ['plan-set-input'],
            displayIds: []
        },
        result: {
            api: '/api/result',
            param: 'value',
            min: 0,
            max: 9999,
            inputIds: ['result-input'],
            displayIds: ['total-result']  // 
        },
        resultSet: {
            api: '/api/result-set',
            param: 'value',
            min: 0,
            max: 255,
            inputIds: ['result-set-input'],
            displayIds: []
        },
        planMax: {                            
            api: '/api/planmax-set',
            param: 'value',
            min: 1000,
            max: 9999,
            inputIds: ['plan-max-input'],
            displayIds: []                      
        },
        timeIncrease: {
        api: '/api/autoplan',       
        param: 'speed',              
        min: 50,                   // 0.5s x 100 = 50 
        max: 10000,                // 100s x 100 = 10000     
        inputIds: ['time-increase-input', 'planSpeedInput'],  // Sync 2 inputs
        displayIds: []
        }
    };

    // Biến tracking
      let currentValues = {
          plan: 0,
          planSet: 0,
          result: 0,
          resultSet: 0,
          planMax: 9999,               
          timeIncrease: 1          
      };

      let previousValues = {
          plan: null,
          planSet: null,
          result: null,
          resultSet: null,
          planMax: null,
          timeIncrease: null                          
      };

    

    // ============ SIDEBAR TOGGLE ============
    const hamburger = document.getElementById('hamburger');
    const sidebar = document.getElementById('sidebar');
    const overlay = document.getElementById('sidebarOverlay');
    
    hamburger.addEventListener('click', () => {
      hamburger.classList.toggle('active');
      sidebar.classList.toggle('active');
      overlay.classList.toggle('active');
    });
    
    overlay.addEventListener('click', () => {
      hamburger.classList.remove('active');
      sidebar.classList.remove('active');
      overlay.classList.remove('active');
    });
    
    // ============ MENU NAVIGATION ============
    function showPage(page, event) {
      event.preventDefault();
      
      // Remove active from all
      document.querySelectorAll('.menu-item').forEach(item => {
        item.classList.remove('active');
      });
      
      // Add active to clicked
      event.currentTarget.classList.add('active');
      
      // Close sidebar on mobile
      if (window.innerWidth <= 768) {
        hamburger.classList.remove('active');
        sidebar.classList.remove('active');
        overlay.classList.remove('active');
      }
      
      console.log('Navigate to:', page);
      // Add page navigation logic here
    }
    
    function restartESP(event) {
      event.preventDefault();
      if (confirm('Bạn có chắc muốn khởi động lại ESP32?')) {
        fetch('/api/reset', {method: 'POST'})
          .then(() => alert('ESP32 đang khởi động lại...'));
      }
    }
    
    // ============ TOTAL PLAN MODAL ============
    let autoRunning = false;

    function updateAutoButtons(running) {
      autoRunning = running;
      const startBtn = document.getElementById('autoStartBtn');
      const stopBtn = document.getElementById('autoStopBtn');
      if (startBtn && stopBtn) {
        startBtn.style.display = running ? 'none' : 'inline-block';
        stopBtn.style.display = running ? 'inline-block' : 'none';
      }
    }




    function openTotalPlanModal() {
      console.log('[Debug] Opening modal - fetching /api/status');
      fetch('/api/status')
        .then(r => {
          if (!r.ok) throw new Error('HTTP error: ' + r.status);
          return r.json();
        })
        .then(data => {
          console.log('[Debug] Status loaded:', data);
          const planValue = data.plan || 0;
          const speedInSeconds = ((data.planDelay || 1000) / 1000).toFixed(1);

          document.getElementById('currentPlanDisplay').value = planValue;
          document.getElementById('totalPlanInput').value = planValue;
          document.getElementById('planSpeedInput').value = speedInSeconds;

          updateAutoButtons(data.planRunning || false);

          document.getElementById('totalPlanModalError').textContent = '';
          document.getElementById('totalPlanModal').style.display = 'flex';
          document.getElementById('totalPlanInput').focus();
        })
        .catch(err => {
          console.error('[Debug] Load status error:', err);
          document.getElementById('totalPlanModalError').textContent = 'Lỗi tải dữ liệu!';
        });
    }

    function closeTotalPlanModal() {
      document.getElementById('totalPlanModal').style.display = 'none';
    }
        // FUNC [API] Settings Table //
          
          function loadAllSettings() {
              fetch('/api/status')
                  .then(r => r.json())
                  .then(data => {
                      currentValues.plan      = data.plan || 0;
                      currentValues.planSet   = data.planMultiple || 1;
                      currentValues.result    = data.result || 0;
                      currentValues.resultSet = data.counterMultiple || 1;
                      currentValues.planMax   = data.planMax || 9999;
                    currentValues.timeIncrease = (data.planDelay || 1000) / 10;  // ms → centiseconds (x100)

                      //ping không cho Plan set hơn PlanMax

                      const planMax = currentValues.planMax;
                      document.getElementById('plan-input')?.setAttribute('max', planMax);
                      document.getElementById('totalPlanInput')?.setAttribute('max', planMax);
                      if (data.displayEnabled !== undefined) {
                          displayEnabled = data.displayEnabled;
                          const powerBtn = document.querySelector('.power-button');
                          if (powerBtn) {
                              if (displayEnabled) {
                                  powerBtn.classList.remove('off');
                                  powerBtn.classList.add('on');
                              } else {
                                  powerBtn.classList.remove('on');
                                  powerBtn.classList.add('off');
                              }
                          }
                      }
                      // Update UI tất cả fields
                      Object.keys(currentValues).forEach(field => {
                          updateFieldDisplay(field, currentValues[field]);
                      });

                      console.log('Loaded all settings:', currentValues);
                  })
                  .catch(err => console.error('Failed to load settings:', err));
          }

          //========== TAB SWITCHING ==========//
          function switchTab(tab) {
              // Update button states
              document.querySelectorAll('.tab-btn').forEach(btn => btn.classList.remove('active'));
              
              if (tab === 'settings') {
                  document.getElementById('settings-tab-btn').classList.add('active');
                  document.getElementById('settings-table').style.display = 'block';
                  document.getElementById('device-config-table').style.display = 'none';
              } else if (tab === 'device-config') {
                  document.getElementById('device-config-tab-btn').classList.add('active');
                  document.getElementById('settings-table').style.display = 'none';
                  document.getElementById('device-config-table').style.display = 'block';
              }
          }

          //========== LOAD DEVICE CONFIG ==========//
          function loadDeviceConfig() {
              fetch('/api/device-config')
                  .then(r => r.json())
                  .then(data => {
                      document.getElementById('line-name-input').value = data.lineName || '';
                      document.getElementById('device-id-input').value = data.Device || 1;
                      console.log('Device config loaded:', data);
                  })
                  .catch(err => console.error('Failed to load device config:', err));
          }
          //========== SAVE DEVICE CONFIG ==========//
          let saveDeviceConfigTimer = null;

          function autoSaveDeviceConfig() {
              clearTimeout(saveDeviceConfigTimer);
              
              saveDeviceConfigTimer = setTimeout(() => {
                  const lineName = document.getElementById('line-name-input').value.trim();
                  const deviceId = parseInt(document.getElementById('device-id-input').value);
                  
                  // Validate (im lặng, không alert)
                  if (!lineName || isNaN(deviceId) || deviceId < 1 || deviceId > 255) {
                      console.log('Invalid device config, skip save');
                      return;
                  }
                  
                  const params = `lineName=${encodeURIComponent(lineName)}&Device=${deviceId}`;
                  
                  fetch('/api/device-config', {
                      method: 'POST',
                      headers: {'Content-Type': 'application/x-www-form-urlencoded'},
                      body: params
                  })
                  .then(r => {
                      if (!r.ok) throw new Error('Save failed');
                      console.log('[Device config]: saved silently');
                  })
                  .catch(err => {
                      console.error('[Save device config error:]', err);
                  });
              }, 300);  // Đợi 300ms sau lần gọi cuối
          }
          //========== CHANGE PASSWORD MODAL ==========//
          function openChangePasswordModal() {
              document.getElementById('changePasswordError').textContent = '';
              document.getElementById('oldPasswordInput').value = '';
              document.getElementById('newPasswordInput').value = '';
              document.getElementById('confirmPasswordInput').value = '';
              document.getElementById('changePasswordModal').style.display = 'flex';
              document.getElementById('oldPasswordInput').focus();
          }

          function closeChangePasswordModal() {
              document.getElementById('changePasswordModal').style.display = 'none';
          }

          document.getElementById('changePasswordForm').onsubmit = function(e) {
              e.preventDefault();
              
              const oldPwd = document.getElementById('oldPasswordInput').value;
              const newPwd = document.getElementById('newPasswordInput').value;
              const confirmPwd = document.getElementById('confirmPasswordInput').value;
              const errorDiv = document.getElementById('changePasswordError');
              
              // Validate
              if (!oldPwd || !newPwd || !confirmPwd) {
                  errorDiv.textContent = 'Vui lòng điền đầy đủ thông tin!';
                  return;
              }
              
              if (newPwd !== confirmPwd) {
                  errorDiv.textContent = 'Mật khẩu mới không khớp!';
                  return;
              }
              
              if (newPwd.length < 1 || newPwd.length > 31) {
                  errorDiv.textContent = 'Mật khẩu phải từ 1-31 ký tự!';
                  return;
              }
              
              // Send request
              const params = `oldPassword=${encodeURIComponent(oldPwd)}&newPassword=${encodeURIComponent(newPwd)}`;
              
              fetch('/api/change-password', {
                  method: 'POST',
                  headers: {'Content-Type': 'application/x-www-form-urlencoded'},
                  body: params
              })
              .then(r => r.json())
              .then(data => {
                  if (data.success) {
                      errorDiv.textContent = '✅ Đổi mật khẩu thành công!';
                      errorDiv.style.color = '#28a745';
                      setTimeout(() => {
                          closeChangePasswordModal();
                          errorDiv.style.color = '#d9363e';
                      }, 1500);
                  } else {
                      errorDiv.textContent = '❌ ' + (data.message || 'Đổi mật khẩu thất bại');
                      errorDiv.style.color = '#d9363e';
                  }
              })
              .catch(err => {
                  console.error('Change password error:', err);
                  errorDiv.textContent = '❌ Lỗi kết nối!';
              });
          };

          //========== UPDATE UI DISPLAY ==========//

          function updateFieldDisplay(fieldType, value) {
              const config = FIELD_CONFIG[fieldType];
              if (!config) return;
              
              // Update inputs
              config.inputIds.forEach(id => {
                  const elem = document.getElementById(id);
                  if (elem) elem.value = value;
              });
              
              // Update displays (big numbers)
              config.displayIds.forEach(id => {
                  const elem = document.getElementById(id);
                  if (elem) {
                      if (elem.tagName === 'INPUT') {
                          elem.value = value;
                      } else {
                          elem.textContent = value;
                      }
                  }
              });
              
              console.log(`UI updated - ${fieldType}:`, value);
          }

          //========== GENERIC AUTO SAVE ==========//

          function autoSaveField(fieldType, inputId) {
              const config = FIELD_CONFIG[fieldType];  
              if (!config) return;
              
              const input = document.getElementById(inputId);
              if (!input) return;
              
              let newValue = parseInt(input.value);
              
              if (isNaN(newValue) || newValue < config.min) {
                  input.value = currentValues[fieldType];  
                  return;
              }
              
              if (fieldType === 'plan') {
                  const maxAllowed = currentValues.planMax || 9999;
                  if (newValue > maxAllowed) {
                      input.value = currentValues[fieldType];
                      return;
                  }
              }
              
              if (newValue > config.max) {
                  newValue = config.max;
                  input.value = config.max;
              }
              
              const oldValue = currentValues[fieldType];  
              input.disabled = true;
              let valueToSend = newValue;
              if (fieldType === 'timeIncrease') {
                  valueToSend = Math.round(newValue * 10);  // seconds → ms
              }
              fetch(config.api, {  
                  method: 'POST',
                  headers: { 'Content-Type': 'application/x-www-form-urlencoded' },
                  body: config.param + '=' + valueToSend  
              })

              .then(response => {
                  if (response.ok) {
                      previousValues[fieldType] = oldValue;  
                      currentValues[fieldType] = newValue;   
                      updateFieldDisplay(fieldType, newValue);  
                      console.log(`${fieldType} saved:`, newValue);
                  } else {
                      throw new Error('Server rejected');
                  }
              })
              .catch(err => {
                  console.error(`Save ${fieldType} failed:`, err);
                  input.value = oldValue;
              })
              .finally(() => {
                  input.disabled = false;
              });
          }

          //========== GENERIC UNDO ==========//

          function undoLastField(fieldType) {
              const config = FIELD_CONFIG[fieldType];
              const prevValue = previousValues[fieldType];
              
              if (prevValue === null) {
                  console.log(` No previous ${fieldType} to undo`);
                  return;
              }
              
              // Update tất cả inputs về previous
              config.inputIds.forEach(id => {
                  const elem = document.getElementById(id);
                  if (elem) elem.value = prevValue;
              });
              
              // Gửi về BE
              fetch(config.api, {
                  method: 'POST',
                  headers: { 'Content-Type': 'application/x-www-form-urlencoded' },
                  body: config.param + '=' + prevValue
              })
              .then(response => {
                  if (response.ok) {
                      currentValues[fieldType] = prevValue;
                      previousValues[fieldType] = null;  // Chỉ undo 1 lần
                      updateFieldDisplay(fieldType, prevValue);
                      console.log(` ${fieldType} undid to:`, prevValue);
                  }
              })
              .catch(err => {
                  console.error(`Undo ${fieldType} failed:`, err);
              });
          }

          //========== WRAPPER FUNCTIONS (để dùng trong HTML onclick/onblur) ==========//

          // Plan
          function autoSavePlan(inputId = 'totalPlanInput') {
              autoSaveField('plan', inputId);
          }
          function undoLastPlan() {
              undoLastField('plan');
          }

          // Plan Set
          function autoSavePlanSet(inputId = 'plan-set-input') {
              autoSaveField('planSet', inputId);
          }
          function undoLastPlanSet() {
              undoLastField('planSet');
          }

          // Result
          function autoSaveResult(inputId = 'result-input') {
              autoSaveField('result', inputId);
          }
          function undoLastResult() {
              undoLastField('result');
          }

          // Result Set
          function autoSaveResultSet(inputId = 'result-set-input') {
              autoSaveField('resultSet', inputId);
          }
          function undoLastResultSet() {
              undoLastField('resultSet');
          }
          // Plan Max
          function autoSavePlanMax(inputId = 'plan-max-input') {
              autoSaveField('planMax', inputId);
          }

          function undoLastPlanMax() {
              undoLastField('planMax');
          }
          // Time Increase
          function autoSaveTimeIncrease(inputId = 'time-increase-input') {
              autoSaveField('timeIncrease', inputId);
          }
          function undoLastTimeIncrease() {
              undoLastField('timeIncrease');
          }


          //========== INIT ON PAGE LOAD ==========//

          document.addEventListener('DOMContentLoaded', loadAllSettings);

          // FUNC [API] Settings Table //


            
    document.getElementById('totalPlanForm').onsubmit = function(e) {
      e.preventDefault();
      const newPlan = parseInt(document.getElementById('totalPlanInput').value);
      if (isNaN(newPlan) || newPlan < 0 || newPlan > 9999) {
        document.getElementById('totalPlanModalError').textContent = 'Giá trị không hợp lệ (0-9999)!';
        return;
      }

      console.log('[Debug] Saving new plan:', newPlan);
      fetch('/api/setplan', {
        method: 'POST',
        headers: {'Content-Type': 'application/x-www-form-urlencoded'},
        body: 'plan=' + newPlan
      })
      .then(r => {
        if (!r.ok) throw new Error('HTTP error: ' + r.status);
        console.log('[Debug] Plan saved OK');
        document.getElementById('total-plan').textContent = newPlan;
        document.getElementById('currentPlanDisplay').value = newPlan;
        document.getElementById('totalPlanModalError').textContent = 'Đã lưu!';
        setTimeout(() => document.getElementById('totalPlanModalError').textContent = '', 2000);
      })
      .catch(err => {
        console.error('[Debug] Save plan error:', err);
        document.getElementById('totalPlanModalError').textContent = 'Lỗi lưu kế hoạch!';
      });
    };

    document.getElementById('speedDecreaseBtn').onclick = function() {
      let input = document.getElementById('planSpeedInput');
      let val = parseFloat(input.value) || 1.0;
      val -= 0.1;
      if (val < 0.5) val = 0.5;
      input.value = val.toFixed(1);
      autoSaveSpeed();
    };

    document.getElementById('speedIncreaseBtn').onclick = function() {
      let input = document.getElementById('planSpeedInput');
      let val = parseFloat(input.value) || 1.0;
      val += 0.1;
      if (val > 10) val = 10;
      input.value = val.toFixed(1);
      autoSaveSpeed();
    };

    function autoSaveSpeed() {
      const speedInSeconds = parseFloat(document.getElementById('planSpeedInput').value) || 1.0;
      if (speedInSeconds < 0.5 || speedInSeconds > 10) {
        document.getElementById('totalPlanModalError').textContent = 'Tốc độ phải từ 0.5 → 10 giây!';
        return;
      }
      const speedInMs = Math.round(speedInSeconds * 1000);

      fetch('/api/autoplan', {
        method: 'POST',
        headers: {'Content-Type': 'application/x-www-form-urlencoded'},
        body: 'action=updatespeed&speed=' + speedInMs
      })
      .then(() => {
        document.getElementById('totalPlanModalError').textContent = 'Tốc độ đã lưu!';
        setTimeout(() => document.getElementById('totalPlanModalError').textContent = '', 2000);
      })
      .catch(err => {
        document.getElementById('totalPlanModalError').textContent = 'Lỗi lưu tốc độ!';
        console.error(err);
      });
    }
      // ============ PASSWORD LOGIN ============

      function togglePasswordVisibility() {
          const passwordInput = document.getElementById('password-input');
          const eyeIcon = document.getElementById('eye-icon');
          const eyeOffIcon = document.getElementById('eye-off-icon');
          
          if (passwordInput.type === 'password') {
              // Show password
              passwordInput.type = 'text';
              eyeIcon.style.display = 'none';
              eyeOffIcon.style.display = 'block';
          } else {
              // Hide password
              passwordInput.type = 'password';
              eyeIcon.style.display = 'block';
              eyeOffIcon.style.display = 'none';
          }
      }
      function submitPassword() {
          const passwordInput = document.getElementById('password-input');
          const password = passwordInput.value.trim();
          const statusMessage = document.getElementById('status-message');
          
          if (!password) {
              statusMessage.textContent = ' Vui lòng nhập mật khẩu';
              statusMessage.style.color = '#d9363e';
              return;
          }
          
          // Hiển thị loading
          statusMessage.textContent = 'Đang kiểm tra...';
          statusMessage.style.color = '#0078d7';
          
          fetch('/api/login', {
              method: 'POST',
              headers: { 'Content-Type': 'application/x-www-form-urlencoded' },
              body: 'password=' + encodeURIComponent(password)
          })
          .then(response => response.json())
          .then(data => {
              if (data.success) {
                  isLoggedIn = true;
                  statusMessage.textContent = ' Đăng nhập thành công!';
                  statusMessage.style.color = '#28a745';
                  
                  // Hiện tab Device Config
                  document.getElementById('device-config-tab-btn').style.display = 'block';
                  
                  // Load device config
                  loadDeviceConfig();
                  
                  console.log('Login successful');
              } else {
                  // Sai mật khẩu
                  statusMessage.textContent = 'Mật khẩu không đúng!';
                  statusMessage.style.color = '#d9363e';
                  passwordInput.value = '';  // Clear input
                  passwordInput.focus();
              }
          })
          .catch(err => {
              console.error('[Login] Error:', err);
              statusMessage.textContent = 'Lỗi kết nối!';
              statusMessage.style.color = '#d9363e';
          });
      }

      // Enter key support
      document.getElementById('password-input')?.addEventListener('keypress', function(e) {
          if (e.key === 'Enter') {
              submitPassword();
          }
      });
      function handlePlay() {
        const btn = document.getElementById('playButton');
        const isRunning = btn.getAttribute('data-running') === 'true';

        let speed = 1000; // Default 1s
        const speedInput = document.getElementById('planSpeedInput');
        if (speedInput && speedInput.value) {
          speed = Math.round(parseFloat(speedInput.value) * 1000);
        }
        
        const action = isRunning ? 'stop' : 'start';
        
        fetch('/api/autoplan', {
          method: 'POST',
          headers: {'Content-Type': 'application/x-www-form-urlencoded'},
          body: `action=${action}&speed=${speed}`
        })
        .then(r => {
          if (!r.ok) throw new Error('HTTP error: ' + r.status);
          updatePlayButton(!isRunning);
          console.log(`[Play] ${action.toUpperCase()} - Running: ${!isRunning}`);
        })
        .catch(err => {
          console.error('[Play] Error:', err);
          alert('Lỗi kết nối!');
        });
      }

    // Hàm update UI của nút Play
    function updatePlayButton(running) {
      const btn = document.getElementById('playButton');
      const text = document.getElementById('playButtonText');
      const icon = document.getElementById('playIcon');
      
      btn.setAttribute('data-running', running);
      
      if (running) {
        // Đang chạy → Hiển thị STOP
        text.textContent = 'Stop';
        btn.classList.add('running');
        
        // Đổi icon thành hình vuông (Stop icon)
        icon.style.borderWidth = '0';
        icon.style.width = '12px';
        icon.style.height = '12px';
        icon.style.background = '#eee';
        icon.style.borderRadius = '2px';
        icon.style.marginLeft = '0';
      } else {
        // Đang dừng → Hiển thị PLAY
        text.textContent = 'Play';
        btn.classList.remove('running');
        
        // Đổi lại icon tam giác
        icon.style.borderWidth = '10px 0 10px 16px';
        icon.style.width = '0';
        icon.style.height = '0';
        icon.style.background = 'transparent';
        icon.style.borderRadius = '0';
        icon.style.marginLeft = '3px';
      }
    }
    //=======Nút Play, Update Trạng Thái của Nút ========//

                //=======Nút Clear========//
      function handleClear() {
          // if (!confirm(' Reset Plan và Result về 0?')) {
          //     return;
          // }
          
          fetch('/api/reset', {
              method: 'POST'
          })
          .then(response => {
              if (response.ok) {
                  // Reset values
                  currentValues.plan = 0;
                  currentValues.result = 0;
                  previousValues.plan = null;
                  previousValues.result = null;
                  
                  // Update UI bằng hàm có sẵn
                  updateFieldDisplay('plan', 0);
                  updateFieldDisplay('result', 0);
                  
                  console.log(' Reset thành công');
              } else {
                  throw new Error('Reset failed');
              }
          })
          .catch(err => {
              console.error(' Reset error:', err);
              alert('Reset thất bại!');
          });
      }
                      //=======Nút Clear========//
                      //=======Nút Power On/Off========//
        function handlePower() {
          const powerBtn = document.querySelector('.power-button');
          
          // Disable button khi đang xử lý
          if (powerBtn) powerBtn.disabled = true;
          
          fetch('/api/display-toggle', {
              method: 'POST'
          })
          .then(response => {
              if (!response.ok) throw new Error('Toggle failed');
              return response.json();
          })
          .then(data => {
              displayEnabled = data.displayEnabled;
              
              // Update button style
              if (powerBtn) {
                  if (displayEnabled) {
                      powerBtn.classList.remove('off');
                      powerBtn.classList.add('on');
                      console.log('Display ON');
                  } else {
                      powerBtn.classList.remove('on');
                      powerBtn.classList.add('off');
                      console.log(' Display OFF');
                  }
              }
          })
          .catch(err => {
              console.error(' Toggle display error:', err);
          })
          .finally(() => {
              if (powerBtn) powerBtn.disabled = false;
          });
        }
                      //=======Nút Power On/Off========//                



    document.getElementById('autoStartBtn').onclick = function() {
      const speedInSeconds = parseFloat(document.getElementById('planSpeedInput').value) || 1.0;
      if (speedInSeconds < 0.5 || speedInSeconds > 10) {
        document.getElementById('totalPlanModalError').textContent = 'Tốc độ phải từ 0.5 → 10 giây!';
        return;
      }
      const speedInMs = Math.round(speedInSeconds * 1000);

      fetch('/api/autoplan', {
        method: 'POST',
        headers: {'Content-Type': 'application/x-www-form-urlencoded'},
        body: 'action=start&speed=' + speedInMs
      })
      .then(r => {
        if (!r.ok) throw new Error('HTTP error: ' + r.status);
        updateAutoButtons(true);
        document.getElementById('totalPlanModalError').textContent = 'START thành công!';
        setTimeout(() => document.getElementById('totalPlanModalError').textContent = '', 2000);
      })
      .catch(err => {
        console.error(err);
        document.getElementById('totalPlanModalError').textContent = 'Lỗi START!';
      });
    };

    document.getElementById('autoStopBtn').onclick = function() {
      fetch('/api/autoplan', {
        method: 'POST',
        headers: {'Content-Type': 'application/x-www-form-urlencoded'},
        body: 'action=stop'
      })
      .then(r => {
        if (!r.ok) throw new Error('HTTP error: ' + r.status);
        updateAutoButtons(false);
        document.getElementById('totalPlanModalError').textContent = 'STOP thành công!';
        setTimeout(() => document.getElementById('totalPlanModalError').textContent = '', 2000);
      })
      .catch(err => {
        console.error(err);
        document.getElementById('totalPlanModalError').textContent = 'Lỗi STOP!';
      });
    };

    function updateTotalCard(plan, result) {
      let totalCard = document.getElementById('total-card');
      if (totalCard) {
        totalCard.style.display = 'block';
        document.getElementById('total-plan').textContent = plan;
        document.getElementById('total-result').textContent = result;
      }
    }

    // ============ COUNTERS ============
    let counters = [];
    let currentCounterId = 0;

    function loadCounters() {
      fetch('/api/counters')
        .then(r => r.json())
        .then(data => {
          counters = data;
          renderDashboard();
          console.log('[Debug] Counters loaded:', counters);
        })
        .catch(err => {
          console.error('[Debug] Load counters error:', err);
        });
    }

    document.addEventListener('DOMContentLoaded', function() {
      loadCounters();
    });

    function renderDashboard() {
      const dash = document.getElementById('dashboard');
      dash.innerHTML = '';
      counters.forEach((c, idx) => {
        dash.innerHTML += `
        <div class="card" data-id="${c.id}">
          <div class="card-header">
            <span class="card-id">#${c.id}</span>
            <span><h3 class="card-name" id="name-${c.id}">${c.name}</h3></span>
            <button class="setting-btn" onclick="openSettingModal(${c.id})">&#9881;</button>
          </div>
          <div class="input-row">
            <label>Sản Lượng</label>
            <input type="number" id="result-${c.id}" value="${c.result}" onchange="updateResult(${c.id}, this.value)">
          </div>
          <button class="reset-btn" onclick="resetCounter(${c.id})">Reset</button>
        </div>
        `;
      });
    }

    function updateResult(id, value) {
      const result = parseInt(value);
      if (isNaN(result) || result < 0) return;
      
      const idx = counters.findIndex(c => c.id === id);
      if (idx >= 0) {
        counters[idx].result = result;
      }
      
      fetch('/api/counter/update', {
        method: 'POST',
        headers: {'Content-Type': 'application/x-www-form-urlencoded'},
        body: `id=${id}&result=${result}`
      })
      .then(r => {
        if (!r.ok) throw new Error('HTTP error: ' + r.status);
        console.log(`[Debug] Counter ${id} result updated to ${result}`);
      })
      .catch(err => {
        console.error('[Debug] Update result error:', err);
      });
    }

    const resetBtn = document.getElementById("resetBtn");
    const modal = document.getElementById("resetModal");
    const confirmReset = document.getElementById("confirmReset");
    const cancelReset = document.getElementById("cancelReset");

    resetBtn.addEventListener("click", () => {
      modal.style.display = "flex";
    });

    cancelReset.addEventListener("click", () => {
      modal.style.display = "none";
    });

    confirmReset.addEventListener("click", async () => {
      try {
        const res = await fetch("/api/resetResult", {
          method: "POST",
          headers: { "Content-Type": "application/x-www-form-urlencoded" },
          body: "cmnd=resetResult"
        });
        document.getElementById("total-result").textContent = 0;
      } catch (err) {
        alert("Không thể kết nối đến server!");
        console.error(err);
      }
      modal.style.display = "none";
    });

    window.onclick = (e) => {
      if (e.target === modal) modal.style.display = "none";
    };

    function resetCounter(id) {
      document.getElementById(`result-${id}`).value = 0;
      updateResult(id, 0);
    }

    function openSettingModal(id) {
      currentCounterId = id;
      const counter = counters.find(c => c.id === id);
      if (!counter) return;
      
      document.getElementById('modalTitle').textContent = `Cài Đặt Counter #${id}`;
      document.getElementById('modalName').value = counter.name;
      document.getElementById('modalInc').value = counter.multiple;
      document.getElementById('modalFilter').value = counter.filter;
      
      document.getElementById('modalError').textContent = '';
      document.getElementById('settingModal').style.display = 'flex';
    }

    function closeModal() {
      document.getElementById('settingModal').style.display = 'none';
    }

    document.getElementById('modalForm').onsubmit = function(e) {
      e.preventDefault();
      
      const name = document.getElementById('modalName').value.trim();
      const multiple = parseInt(document.getElementById('modalInc').value);
      const filter = parseInt(document.getElementById('modalFilter').value);
      
      if (!name) {
        document.getElementById('modalError').textContent = 'Tên không được để trống!';
        return;
      }
      if (multiple < 1 || multiple > 1000) {
        document.getElementById('modalError').textContent = 'Bội số phải từ 1-1000!';
        return;
      }
      if (filter < 0 || filter > 10000) {
        document.getElementById('modalError').textContent = 'Độ trễ phải từ 0-10000!';
        return;
      }
      
      const params = `id=${currentCounterId}&name=${encodeURIComponent(name)}&multiple=${multiple}&filter=${filter}`;
      fetch('/api/counter/update', {
        method: 'POST',
        headers: {'Content-Type': 'application/x-www-form-urlencoded'},
        body: params
      })
      .then(r => {
        if (!r.ok) throw new Error('HTTP error: ' + r.status);
        
        const idx = counters.findIndex(c => c.id === currentCounterId);
        if (idx >= 0) {
          counters[idx].name = name;
          counters[idx].multiple = multiple;
          counters[idx].filter = filter;
          document.getElementById(`name-${currentCounterId}`).textContent = name;
        }
        
        document.getElementById('modalError').textContent = '✅ Đã lưu!';
        document.getElementById('modalError').style.color = 'green';
        
        setTimeout(() => {
          closeModal();
          document.getElementById('modalError').textContent = '';
          document.getElementById('modalError').style.color = 'red';
        }, 1000);
      })
      .catch(err => {
        console.error(err);
        document.getElementById('modalError').textContent = '❌ Lỗi lưu!';
      });
    };

    // ============ WEBSOCKET ============
    const socket = new WebSocket('ws://' + location.host + '/ws');
    socket.onmessage = function(event) {
      const data = JSON.parse(event.data);
      
      if (data.type === 'update') {
        // Update Plan/Result
        if (data.totalPlan !== undefined || data.plan !== undefined) {
          const currentPlan = data.totalPlan || data.plan;
          document.getElementById('total-plan').textContent = currentPlan;
          
          // Update modal nếu đang mở
          const currentDisplay = document.getElementById('currentPlanDisplay');
          if (currentDisplay && document.getElementById('totalPlanModal').style.display === 'flex') {
            currentDisplay.value = currentPlan;
          }
        }
        
        if (data.totalResult !== undefined) {
          document.getElementById('total-result').textContent = data.totalResult;
        }
        
        if (data.planRunning !== undefined) {
          updatePlayButton(data.planRunning);
        }
        
        // Update OT
        if (data.otHours !== undefined && data.otMinutes !== undefined) {
          document.getElementById('ot-hours').textContent = data.otHours < 10 ? '0' + data.otHours : data.otHours;
          document.getElementById('ot-minutes').textContent = data.otMinutes < 10 ? '0' + data.otMinutes : data.otMinutes;
        }
      }
    };
  </script>
</body>
</html>
)====";