export function calculateDelay(
    previous: string,
    current: string
): number {
    return new Date(current).getTime() -
           new Date(previous).getTime();
}