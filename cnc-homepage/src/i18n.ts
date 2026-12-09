export const languages = ['de', 'en'] as const;
export type Lang = (typeof languages)[number];

export const ui = {
  de: {
    site: 'Werkstatt-CNC', home: 'Start', blog: 'Blog', other: 'English',
    heroTitle: 'Meine private CNC-Maschine',
    heroText: 'Von der Handkurbel zum G-Code: Umbausatz, GRBL auf dem Arduino, ein selbstgebautes Pendant und GRBL-Plotter.',
    cta: 'Zur Maschine', topics: 'Das Projekt', latest: 'Neues aus der Werkstatt',
    more: 'Weiterlesen', next: 'Weiter', footer: 'Privates Hobbyprojekt. Nachbau auf eigene Gefahr.',
  },
  en: {
    site: 'Workshop CNC', home: 'Home', blog: 'Blog', other: 'Deutsch',
    heroTitle: 'My home CNC machine',
    heroText: 'From hand wheels to G-code: conversion kit, GRBL on an Arduino, a home-built pendant and GRBL-Plotter.',
    cta: 'Meet the machine', topics: 'The project', latest: 'Workshop news',
    more: 'Read more', next: 'Next', footer: 'Private hobby project. Build at your own risk.',
  },
} as const;

// Adresse inkl. Basisordner / URL including base folder
export const url = (path = '') => `${import.meta.env.BASE_URL.replace(/\/$/, '')}/${path}`;

// "de/maschine" -> "maschine"
export const slugOf = (id: string) => id.split('/').slice(1).join('/');
export const inLang = (lang: Lang) => ({ id }: { id: string }) => id.startsWith(lang + '/');
