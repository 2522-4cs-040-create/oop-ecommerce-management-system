# oop-ecommerce-management-system
OOP semester project for an e-commerce management system with a C++ backend and React frontend.

## Usman ka Customer Portal

PowerShell mein project root se start karo. Node.js, npm aur C++17 wala g++ PATH mein chahiye.

```powershell
Set-Location Frontend
npm.cmd ci
npm.cmd run dev
```

Dependencies installed hon to pehli dafa ke baad sirf `npm.cmd run dev` chalao.
Vite start hote waqt C++ compile karta hai. C++ edit ke baad server restart karo.
Terminal ka local URL kholo, Customer choose karo, customer select karo aur catalogue se cart mein items daalo.
Place Order ke baad Order History aur Payment Records check karo.

### Console aur file

Doosri PowerShell window mein project root se ye commands chalao.

```powershell
g++ -std=c++17 Round1_Usman.cpp -o usman.exe
.\usman.exe
```

- Dono interfaces project root ki `customer-store.txt` use karte hain. C++ har successful change par file save karta hai.
- Console se product edit karne ke baad browser reload karo. Browser se changes ke baad console dobara kholo.
- File mein C customer, P product, O order aur payment, I order item hai. END file ka aakhri record hai.
- File read error aaye to original ki copy bana kar records check karo. File delete karne se purani history chali jayegi.
- 100 products, 100 customers aur 100 orders ki limit hai. Cart temporary hai. Card aur bank payments demo hain.
- Vite dev aur preview par `/api/customer` C++ program chalata hai. Sirf static dist folder serve karne se API nahi chalti.
- Ye local demo hai. Sample data use karo. Admin Portal, purana localStorage aur Backend/main.cpp alag hain.

### Test

Frontend folder mein `node --test tests/customer-api.test.js` temporary file par checkout aur validation check karta hai.
