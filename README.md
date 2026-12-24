# OOP E-Commerce Management System

Salik (035) ka Admin aur Usman (040) ka Customer Portal ab ek C++ program aur ek data file use karte hain. Ye local semester demo hai. Real payments, login aur production access control is mein shamil nahi hain.

## Windows par React chalao

PowerShell mein project folder se ye commands chalao. Node.js, npm aur C++17 wala g++ PATH mein chahiye.

```powershell
Set-Location Frontend
npm.cmd ci
npm.cmd run dev
```

Dependencies pehle se installed hon to npm ci skip karo. Terminal ka URL browser mein kholo. Vite khud Backend/main.cpp compile karta hai. C++ edit ke baad server restart karo. Static dist folder akela API nahi chalata.

## Demo

1. Admin > Products mein product add karo. ID, naam ya category se search karo. Price poore rupees mein aur stock zero ya zyada rakho.
2. Customers mein naam, email ya phone enter karo. Doosra phone aur address optional hain. Order history wale customer ko delete nahi kar sakte.
3. Main Menu > Customer se customer select karo. Product Catalogue mein products cart mein daalo. Shopping Cart mein quantity aur total dekh kar Place Order dabao.
4. Admin > Orders mein poore order ka status badlo. Pending ya Shipped order ke products delete nahi honge. Cancel karne par stock wapas aata hai. Delivered aur Cancelled final hain.
5. Sales & Billing mein bill, delivered sales aur products/orders ke text exports dekho. Overview ki Order Value mein active orders bhi shamil hain.
6. Customer > Order History aur Payment Records check karo. Do tabs khuli hon to Refresh records dabao. Cash on Delivery delivery ke baad Paid dikhti hai. Card aur bank transfer demo hain.

## C++ console

Project root se alag PowerShell window mein chalao.

```powershell
g++ -std=c++17 -Wall -Wextra Backend/main.cpp -o store.exe
.\store.exe
```

1 se Admin aur 2 se Customer khulta hai. Admin options 1-6 products, 7-8 orders, 9 profile, 10-13 customers, 14 sales report, 15 inventory aur order summary, 16 OOP viva demo hain. Customer menu mein 10 se customer select karo. Console aur browser mein aik hi waqt changes hon to purana data overwrite nahi hoga. Console dobara kholo.

## Code samajhne ke liye

- Backend/main.cpp mein main menu, Admin menu, orders aur report hain.
- Backend/PortalUsers.h mein User parent class aur Admin, Customer child classes hain.
- Backend/Store.h mein Product aur Order ki classes hain.
- Backend/AdminActions.h mein product/customer CRUD, order status aur cancellation hain.
- Backend/ShoppingMenu.h mein cart aur checkout ka console menu hai.
- Backend/CustomerStore.h mein load, save aur checkout hain.
- Frontend/customerApi.js React ki /api/customer request C++ program tak le jata hai.
- Round1_Usman.cpp alag practice entry point hai. Dono main files ko ek command mein compile mat karo.

## OOP aur STL ka viva

Console mein 1 phir 15 chalao. Product IDs ki sorted list, kam stock, sab se purane pending orders, latest orders aur delivered totals dikhenge. 16 chalao to sample objects par OOP ka demo chalega. Demo se actual inventory ya orders change nahi hote.

| File | Concept aur example |
|---|---|
| Backend/Store.h | Product ka default constructor parameterized constructor ko call karta hai. Product::count aur Order::count shared counters hain. Order ke andar Item nested class hai. Order apne items khud rakhta hai (composition). |
| Backend/Cart.h | Cart new[] se memory leta hai aur destructor delete[] se free karta hai. Friend function occupiedSlots products ginta hai. Friend class CartView sirf array parhti hai. |
| Backend/OopDemo.h | Shallow view mein 5, deep copy mein 2 aur move ke baad naye cart mein 2 hai. Function khatam hone par live carts 0 hone chahiye. CartView ko original array free hone ke baad use nahi karna. |
| Backend/OopDemo.h | StoreManager do parent classes se inherit karta hai. Dono ka StaffBadge virtual base hai. Reference se Store manager aur base copy se Staff print hota hai (object slicing). showBadge ke do versions overloading hain. |
| Backend/PortalUsers.h | Abstract User ki do child classes Admin aur Customer hain. Parent pointer par displayProfile() customer ka override chalata hai. Virtual destructor aur unique_ptr dynamic object ko safely release karte hain. |
| Backend/CustomerStore.h | Global vectors products aur customers rakhte hain. findById function template search karta hai. checkQuantity invalid stock par exception throw karta hai. Checkout usay catch karke order rokta hai. |
| Backend/StoreReport.h | CustomerOrder customer aur order ke references rakhta hai (aggregation). CustomerTotals template map mein count ya amount rakhta hai. set unique customers, queue purane orders pehle, stack naye orders pehle aur list low stock dikhati hai. unordered_map se stock milta hai. |

### Salik ka Round 1

Ye standalone console hai. Iska customers.txt combined app ki customer-store.txt se alag hai. Project root se chalao.

```powershell
g++ -std=c++17 "Round 1 Salik.cpp" -o salik.exe
.\salik.exe
```

1 list, 2 ID search, 3 add, 4 update, 5 delete aur 0 exit hai. Har successful change file mein save hota hai.

## Data aur testing

Project root ki customer-store.txt pehli request par banti hai. Browser localStorage aur purani products.txt, customers.txt aur orders.txt automatically import nahi hotin. Purani STORE1 file mein har ordered product ka unique naam match hona chahiye. Save karne ke baad format STORE2 ho jata hai. Purani file use karne se pehle backup rakho.

C customer, D deleted customer ki reserved ID, P product, O order aur I order ki item hai. END file ka aakhri record hai. Arrays mein 100 products, 100 customer IDs aur 100 orders ki limit hai. Cart temporary hai. File error aaye to original ka backup banao aur records check karo.

Frontend folder mein tests alag temporary data use karte hain.

```powershell
node --test tests/customer-api.test.js tests/console.test.js
npm.cmd run lint
npm.cmd run build
```
