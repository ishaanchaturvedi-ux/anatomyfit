import { EXERCISES, MALE_EXERCISES, FEMALE_EXERCISES } from '../data/exercises';
import { Exercise, ExerciseFilterState } from '../types/exercise';
import { ModelGender } from '../types/anatomy';

export const exerciseService = {
  async getAllExercises(gender: ModelGender = 'male'): Promise<Exercise[]> {
    return gender === 'female' ? FEMALE_EXERCISES : MALE_EXERCISES;
  },

  async getExerciseById(id: string): Promise<Exercise | undefined> {
    return EXERCISES.find((e) => e.id === id);
  },

  async filterExercises(filters: Partial<ExerciseFilterState>, gender: ModelGender = 'male'): Promise<Exercise[]> {
    const dataset = gender === 'female' ? FEMALE_EXERCISES : MALE_EXERCISES;

    return dataset.filter((ex) => {
      // Keyword search
      if (filters.search && filters.search.trim() !== '') {
        const query = filters.search.toLowerCase();
        const matchesName = ex.name.toLowerCase().includes(query);
        const matchesDesc = ex.description.toLowerCase().includes(query);
        if (!matchesName && !matchesDesc) return false;
      }

      // Muscle group filter
      if (filters.muscleGroupId && filters.muscleGroupId !== 'all') {
        if (!ex.muscleGroupIds.includes(filters.muscleGroupId as any)) return false;
      }

      // Training region filter
      if (filters.trainingRegionId && filters.trainingRegionId !== 'all') {
        if (!ex.trainingRegionIds.includes(filters.trainingRegionId)) return false;
      }

      // Specific muscle filter (Section 14: Muscle ID exact mapping)
      if (filters.muscleId && filters.muscleId !== 'all') {
        const primaryMatch = ex.primaryMuscles?.some((m) => m.muscleId === filters.muscleId);
        const secondaryMatch = ex.secondaryMuscles?.some((m) => m.muscleId === filters.muscleId);
        const stabilizerMatch = ex.stabilizerMuscles?.some((m) => m.muscleId === filters.muscleId);
        if (!primaryMatch && !secondaryMatch && !stabilizerMatch) return false;
      }

      // Training Type
      if (filters.trainingType && filters.trainingType !== 'all') {
        if (ex.trainingType !== filters.trainingType) return false;
      }

      // Difficulty
      if (filters.difficulty && filters.difficulty !== 'all') {
        if (ex.difficulty !== filters.difficulty) return false;
      }

      // Equipment
      if (filters.equipment && filters.equipment !== 'all') {
        if (ex.equipment !== filters.equipment) return false;
      }

      // Movement pattern
      if (filters.movementPattern && filters.movementPattern !== 'all') {
        if (ex.movementPattern !== filters.movementPattern) return false;
      }

      return true;
    });
  },
};
