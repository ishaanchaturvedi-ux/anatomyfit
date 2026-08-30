'use client';

import React from 'react';
import Link from 'next/link';
import { Sparkles, Brain, Dumbbell, Shield, Compass, ChevronRight } from 'lucide-react';

export default function WorkoutsPlaceholderPage() {
  return (
    <div className="relative min-h-[calc(100vh-9rem)] flex flex-col justify-center items-center py-12 text-center">
      {/* Background glow Orbs */}
      <div className="absolute top-1/2 left-1/2 -translate-x-1/2 -translate-y-1/2 w-[500px] h-[500px] bg-purple-600/10 rounded-full blur-[140px] pointer-events-none" />

      <div className="relative z-10 max-w-3xl space-y-6 glass-panel p-8 md:p-12 rounded-3xl border border-white/10 shadow-2xl">
        {/* Badge */}
        <div className="inline-flex items-center gap-2 px-4 py-1.5 rounded-full bg-purple-950/80 border border-purple-500/40 text-purple-300 text-xs font-semibold tracking-wide uppercase shadow-glow-purple">
          <Sparkles className="w-4 h-4 text-purple-400" />
          <span>Phase 2 Blueprint — Coming Soon</span>
        </div>

        {/* Title */}
        <h1 className="font-display font-bold text-3xl sm:text-5xl text-white tracking-tight leading-tight">
          AI-POWERED WORKOUT <br />
          <span className="text-gradient-purple">GENERATION ENGINE</span>
        </h1>

        {/* Subtitle */}
        <p className="text-sm sm:text-base text-gray-300 max-w-xl mx-auto leading-relaxed">
          Custom workout routines automatically constructed based on your target muscle selections, volume requirements, and equipment availability.
        </p>

        {/* Planned Feature Cards */}
        <div className="grid grid-cols-1 sm:grid-cols-3 gap-4 pt-4 text-left">
          <div className="bg-surface-50/60 p-4 rounded-xl border border-white/5 space-y-2">
            <Brain className="w-5 h-5 text-purple-400" />
            <h4 className="font-bold text-sm text-white">Smart Recommendations</h4>
            <p className="text-xs text-gray-400">
              AI algorithm balancing fatigue and multi-muscle emphasis.
            </p>
          </div>

          <div className="bg-surface-50/60 p-4 rounded-xl border border-white/5 space-y-2">
            <Dumbbell className="w-5 h-5 text-cyan-400" />
            <h4 className="font-bold text-sm text-white">Custom Routines</h4>
            <p className="text-xs text-gray-400">
              Generate weight training or calisthenics workout split templates.
            </p>
          </div>

          <div className="bg-surface-50/60 p-4 rounded-xl border border-white/5 space-y-2">
            <Shield className="w-5 h-5 text-emerald-400" />
            <h4 className="font-bold text-sm text-white">Java Backend Sync</h4>
            <p className="text-xs text-gray-400">
              Persist workouts to PostgreSQL via Spring Boot REST APIs.
            </p>
          </div>
        </div>

        {/* Return Button */}
        <div className="pt-4">
          <Link
            href="/anatomy"
            className="inline-flex items-center gap-2 px-6 py-3 rounded-xl text-sm font-bold text-black bg-gradient-to-r from-cyan-400 to-blue-500 shadow-glow-cyan hover:scale-105 transition-all"
          >
            <Compass className="w-4 h-4" />
            <span>Explore 3D Anatomy Explorer</span>
            <ChevronRight className="w-4 h-4" />
          </Link>
        </div>
      </div>
    </div>
  );
}
