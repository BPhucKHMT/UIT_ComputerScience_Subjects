import { defineConfig } from 'vite';

export default defineConfig({
  build: {
    outDir: 'resources/dist',



    emptyOutDir: true,
  },
  base: './', // Important for Neutralino to find assets
});
