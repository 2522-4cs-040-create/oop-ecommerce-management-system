import { defineConfig } from 'vite'
import react from '@vitejs/plugin-react'
import tailwindcss from '@tailwindcss/vite'
import customerApi from './customerApi.js'

export default defineConfig({
  plugins: [react(), tailwindcss(), customerApi],
})
